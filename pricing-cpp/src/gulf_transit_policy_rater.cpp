// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_transit_policy_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfTransitPolicyRater::GulfTransitPolicyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf transit policy");
    }
}

double GulfTransitPolicyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfTransitPolicyRater::baseRate(const GulfTransitPolicyInput& in) const {
    const double rate = lookup("GULF_TRANSIT_POLICY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> GulfTransitPolicyRater::validate(const GulfTransitPolicyInput& in) const {
    std::vector<std::string> problems;
    if (in.policy_no.empty()) problems.emplace_back("policy no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double GulfTransitPolicyRater::rateReserveForTerm(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.RESERVEFORTERM", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitPolicyRater::rateSurchargeForPeril(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.SURCHARGEFORPERIL", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitPolicyRater::rateBrokerageByRoute(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.BROKERAGEBYROUTE", 0.85);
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

double GulfTransitPolicyRater::rateBrokerageForTerm(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.BROKERAGEFORTERM", 1.00);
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

double GulfTransitPolicyRater::rateSurchargeByAge(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.SURCHARGEBYAGE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitPolicyRater::rateBrokerage(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.BROKERAGE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitPolicyRater::rateDiscountByAge(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.DISCOUNTBYAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitPolicyRater::rateSurchargeByRoute(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.SURCHARGEBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitPolicyRater::rateLevyByClass(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.LEVYBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfTransitPolicyRater::rateReserveByAge(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.RESERVEBYAGE", 1.10);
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

double GulfTransitPolicyRater::rateSurchargeByClass(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.SURCHARGEBYCLASS", 1.00);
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

double GulfTransitPolicyRater::rateLevy(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.LEVY", 1.00);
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

double GulfTransitPolicyRater::rateDiscountByClass(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.DISCOUNTBYCLASS", 0.85);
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

double GulfTransitPolicyRater::rateBrokerageForPeril(const GulfTransitPolicyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_TRANSIT_POLICY.BROKERAGEFORPERIL", 0.85);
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

}  // namespace qnm::pricing
