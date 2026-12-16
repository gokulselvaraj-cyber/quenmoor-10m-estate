// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandCessionRater::IberiaInlandCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland cession");
    }
}

double IberiaInlandCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandCessionRater::baseRate(const IberiaInlandCessionInput& in) const {
    const double rate = lookup("IBERIA_INLAND_CESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> IberiaInlandCessionRater::validate(const IberiaInlandCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double IberiaInlandCessionRater::rateCommissionByRoute(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.COMMISSIONBYROUTE", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateExcessByAge(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.EXCESSBYAGE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateLevyForPeril(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.LEVYFORPERIL", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateSurchargeForPeril(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.SURCHARGEFORPERIL", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateBrokerageForTerm(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.BROKERAGEFORTERM", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateSurcharge(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.SURCHARGE", 1.10);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateLevyByClass(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.LEVYBYCLASS", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateLoadingByAge(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.LOADINGBYAGE", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateLoadingByClass(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.LOADINGBYCLASS", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateExcessByClass(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.EXCESSBYCLASS", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateDiscountForPeril(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.DISCOUNTFORPERIL", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateLevyByAge(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.LEVYBYAGE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateExcess(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.EXCESS", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandCessionRater::rateLoading(const IberiaInlandCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_CESSION.LOADING", 1.10);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
