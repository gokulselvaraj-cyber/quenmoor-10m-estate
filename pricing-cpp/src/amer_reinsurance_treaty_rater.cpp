// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceTreatyRater::AmerReinsuranceTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance treaty");
    }
}

double AmerReinsuranceTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceTreatyRater::baseRate(const AmerReinsuranceTreatyInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerReinsuranceTreatyRater::validate(const AmerReinsuranceTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double AmerReinsuranceTreatyRater::rateReserveByClass(const AmerReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TREATY.RESERVEBYCLASS", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceTreatyRater::rateReserveByAge(const AmerReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TREATY.RESERVEBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceTreatyRater::rateBrokerageByAge(const AmerReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TREATY.BROKERAGEBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceTreatyRater::rateSurchargeForPeril(const AmerReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TREATY.SURCHARGEFORPERIL", 1.25);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceTreatyRater::rateLevy(const AmerReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TREATY.LEVY", 1.10);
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

double AmerReinsuranceTreatyRater::rateSurcharge(const AmerReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TREATY.SURCHARGE", 1.25);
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

double AmerReinsuranceTreatyRater::rateBrokerageByRoute(const AmerReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TREATY.BROKERAGEBYROUTE", 0.85);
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

double AmerReinsuranceTreatyRater::rateCommissionForPeril(const AmerReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TREATY.COMMISSIONFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceTreatyRater::rateCommissionByRoute(const AmerReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TREATY.COMMISSIONBYROUTE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceTreatyRater::rateDiscountForTerm(const AmerReinsuranceTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_TREATY.DISCOUNTFORTERM", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
