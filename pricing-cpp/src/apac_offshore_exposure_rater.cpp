// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreExposureRater::ApacOffshoreExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore exposure");
    }
}

double ApacOffshoreExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreExposureRater::baseRate(const ApacOffshoreExposureInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacOffshoreExposureRater::validate(const ApacOffshoreExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacOffshoreExposureRater::rateLoadingForPeril(const ApacOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXPOSURE.LOADINGFORPERIL", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExposureRater::rateReserve(const ApacOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXPOSURE.RESERVE", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExposureRater::rateLoadingForTerm(const ApacOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXPOSURE.LOADINGFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExposureRater::rateExcessByAge(const ApacOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXPOSURE.EXCESSBYAGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExposureRater::rateSurchargeByClass(const ApacOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXPOSURE.SURCHARGEBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreExposureRater::rateLevyByRoute(const ApacOffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_EXPOSURE.LEVYBYROUTE", 1.00);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
