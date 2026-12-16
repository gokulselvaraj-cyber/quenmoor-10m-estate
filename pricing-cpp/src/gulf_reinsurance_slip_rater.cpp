// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceSlipRater::GulfReinsuranceSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance slip");
    }
}

double GulfReinsuranceSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceSlipRater::baseRate(const GulfReinsuranceSlipInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> GulfReinsuranceSlipRater::validate(const GulfReinsuranceSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double GulfReinsuranceSlipRater::rateDiscount(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.DISCOUNT", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSlipRater::rateBrokerageByAge(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.BROKERAGEBYAGE", 0.85);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSlipRater::rateSurchargeByRoute(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.SURCHARGEBYROUTE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSlipRater::rateExcessForPeril(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.EXCESSFORPERIL", 1.25);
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

double GulfReinsuranceSlipRater::rateCommissionByClass(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.COMMISSIONBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSlipRater::rateReserveForPeril(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.RESERVEFORPERIL", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSlipRater::rateExcessByRoute(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.EXCESSBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSlipRater::rateLevyByRoute(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.LEVYBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSlipRater::rateSurchargeForTerm(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.SURCHARGEFORTERM", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSlipRater::rateCommissionForPeril(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.COMMISSIONFORPERIL", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSlipRater::rateBrokerageByRoute(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.BROKERAGEBYROUTE", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSlipRater::rateExcessForTerm(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.EXCESSFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSlipRater::rateLoadingByClass(const GulfReinsuranceSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SLIP.LOADINGBYCLASS", 1.25);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
