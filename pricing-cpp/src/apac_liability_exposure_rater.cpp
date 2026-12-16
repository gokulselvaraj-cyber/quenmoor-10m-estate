// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityExposureRater::ApacLiabilityExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability exposure");
    }
}

double ApacLiabilityExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityExposureRater::baseRate(const ApacLiabilityExposureInput& in) const {
    const double rate = lookup("APAC_LIABILITY_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacLiabilityExposureRater::validate(const ApacLiabilityExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacLiabilityExposureRater::rateSurchargeByClass(const ApacLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXPOSURE.SURCHARGEBYCLASS", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityExposureRater::rateSurchargeForPeril(const ApacLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXPOSURE.SURCHARGEFORPERIL", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityExposureRater::rateLevyForTerm(const ApacLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXPOSURE.LEVYFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityExposureRater::rateBrokerageByRoute(const ApacLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXPOSURE.BROKERAGEBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityExposureRater::rateExcessByAge(const ApacLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXPOSURE.EXCESSBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityExposureRater::rateReserveForPeril(const ApacLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXPOSURE.RESERVEFORPERIL", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityExposureRater::rateBrokerageByAge(const ApacLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXPOSURE.BROKERAGEBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityExposureRater::rateReserve(const ApacLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXPOSURE.RESERVE", 0.85);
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

double ApacLiabilityExposureRater::rateDiscountForPeril(const ApacLiabilityExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_EXPOSURE.DISCOUNTFORPERIL", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
