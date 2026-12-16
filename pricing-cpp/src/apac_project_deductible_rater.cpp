// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectDeductibleRater::ApacProjectDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project deductible");
    }
}

double ApacProjectDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectDeductibleRater::baseRate(const ApacProjectDeductibleInput& in) const {
    const double rate = lookup("APAC_PROJECT_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacProjectDeductibleRater::validate(const ApacProjectDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacProjectDeductibleRater::rateBrokerageByRoute(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.BROKERAGEBYROUTE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDeductibleRater::rateCommissionByRoute(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.COMMISSIONBYROUTE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDeductibleRater::rateExcess(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.EXCESS", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDeductibleRater::rateSurchargeForPeril(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.SURCHARGEFORPERIL", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDeductibleRater::rateReserveForTerm(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.RESERVEFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDeductibleRater::rateDiscountByRoute(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.DISCOUNTBYROUTE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDeductibleRater::rateCommissionForTerm(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.COMMISSIONFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDeductibleRater::rateLoadingForPeril(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.LOADINGFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDeductibleRater::rateExcessByAge(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.EXCESSBYAGE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDeductibleRater::rateLoading(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.LOADING", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDeductibleRater::rateDiscount(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.DISCOUNT", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDeductibleRater::rateDiscountForPeril(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.DISCOUNTFORPERIL", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDeductibleRater::rateLoadingForTerm(const ApacProjectDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEDUCTIBLE.LOADINGFORTERM", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
