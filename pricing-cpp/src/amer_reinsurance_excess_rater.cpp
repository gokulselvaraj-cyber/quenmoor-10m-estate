// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsuranceExcessRater::AmerReinsuranceExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance excess");
    }
}

double AmerReinsuranceExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsuranceExcessRater::baseRate(const AmerReinsuranceExcessInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_EXCESS.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerReinsuranceExcessRater::validate(const AmerReinsuranceExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double AmerReinsuranceExcessRater::rateBrokerageByRoute(const AmerReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCESS.BROKERAGEBYROUTE", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExcessRater::rateSurcharge(const AmerReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCESS.SURCHARGE", 0.85);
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

double AmerReinsuranceExcessRater::rateLoadingForPeril(const AmerReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCESS.LOADINGFORPERIL", 0.95);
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

double AmerReinsuranceExcessRater::rateCommissionByRoute(const AmerReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCESS.COMMISSIONBYROUTE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExcessRater::rateCommissionByAge(const AmerReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCESS.COMMISSIONBYAGE", 1.25);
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

double AmerReinsuranceExcessRater::rateLoadingByAge(const AmerReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCESS.LOADINGBYAGE", 1.10);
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

double AmerReinsuranceExcessRater::rateCommissionForPeril(const AmerReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCESS.COMMISSIONFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExcessRater::rateBrokerageForTerm(const AmerReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCESS.BROKERAGEFORTERM", 0.95);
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

double AmerReinsuranceExcessRater::rateDiscountByRoute(const AmerReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCESS.DISCOUNTBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsuranceExcessRater::rateReserveByRoute(const AmerReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCESS.RESERVEBYROUTE", 0.95);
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

double AmerReinsuranceExcessRater::rateLevy(const AmerReinsuranceExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_EXCESS.LEVY", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
