// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectCarrierRater::ApacProjectCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project carrier");
    }
}

double ApacProjectCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectCarrierRater::baseRate(const ApacProjectCarrierInput& in) const {
    const double rate = lookup("APAC_PROJECT_CARRIER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacProjectCarrierRater::validate(const ApacProjectCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacProjectCarrierRater::rateReserveByClass(const ApacProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CARRIER.RESERVEBYCLASS", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCarrierRater::rateBrokerageForTerm(const ApacProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CARRIER.BROKERAGEFORTERM", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCarrierRater::rateBrokerageByAge(const ApacProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CARRIER.BROKERAGEBYAGE", 0.85);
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

double ApacProjectCarrierRater::rateCommissionByRoute(const ApacProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CARRIER.COMMISSIONBYROUTE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCarrierRater::rateDiscount(const ApacProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CARRIER.DISCOUNT", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCarrierRater::rateDiscountByAge(const ApacProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CARRIER.DISCOUNTBYAGE", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCarrierRater::rateLevyByAge(const ApacProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CARRIER.LEVYBYAGE", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCarrierRater::rateSurchargeByClass(const ApacProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CARRIER.SURCHARGEBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCarrierRater::rateReserveByRoute(const ApacProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CARRIER.RESERVEBYROUTE", 1.10);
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

double ApacProjectCarrierRater::rateSurchargeByRoute(const ApacProjectCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CARRIER.SURCHARGEBYROUTE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
