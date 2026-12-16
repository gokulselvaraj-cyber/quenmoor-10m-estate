// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreExposureRater::OffshoreExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore exposure");
    }
}

double OffshoreExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreExposureRater::baseRate(const OffshoreExposureInput& in) const {
    const double rate = lookup("OFFSHORE_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> OffshoreExposureRater::validate(const OffshoreExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double OffshoreExposureRater::rateReserveByClass(const OffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXPOSURE.RESERVEBYCLASS", 1.00);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreExposureRater::rateLoadingForTerm(const OffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXPOSURE.LOADINGFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreExposureRater::rateLevyByAge(const OffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXPOSURE.LEVYBYAGE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreExposureRater::rateLoading(const OffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXPOSURE.LOADING", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreExposureRater::rateDiscountByRoute(const OffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXPOSURE.DISCOUNTBYROUTE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreExposureRater::rateReserveByRoute(const OffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXPOSURE.RESERVEBYROUTE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreExposureRater::rateLoadingByAge(const OffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXPOSURE.LOADINGBYAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreExposureRater::rateExcessByClass(const OffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXPOSURE.EXCESSBYCLASS", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreExposureRater::rateSurchargeForPeril(const OffshoreExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_EXPOSURE.SURCHARGEFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
