// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreSlipRater::AmerOffshoreSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore slip");
    }
}

double AmerOffshoreSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreSlipRater::baseRate(const AmerOffshoreSlipInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerOffshoreSlipRater::validate(const AmerOffshoreSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double AmerOffshoreSlipRater::rateExcessForPeril(const AmerOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SLIP.EXCESSFORPERIL", 1.25);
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

double AmerOffshoreSlipRater::rateSurchargeForTerm(const AmerOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SLIP.SURCHARGEFORTERM", 1.00);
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

double AmerOffshoreSlipRater::rateReserveByRoute(const AmerOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SLIP.RESERVEBYROUTE", 1.25);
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

double AmerOffshoreSlipRater::rateSurchargeByAge(const AmerOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SLIP.SURCHARGEBYAGE", 1.00);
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

double AmerOffshoreSlipRater::rateReserveByClass(const AmerOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SLIP.RESERVEBYCLASS", 0.85);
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

double AmerOffshoreSlipRater::rateLoadingForTerm(const AmerOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SLIP.LOADINGFORTERM", 1.10);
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

double AmerOffshoreSlipRater::rateCommissionByRoute(const AmerOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SLIP.COMMISSIONBYROUTE", 1.25);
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

double AmerOffshoreSlipRater::rateBrokerageByRoute(const AmerOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SLIP.BROKERAGEBYROUTE", 1.10);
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

double AmerOffshoreSlipRater::rateBrokerageForPeril(const AmerOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SLIP.BROKERAGEFORPERIL", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreSlipRater::rateCommissionForTerm(const AmerOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SLIP.COMMISSIONFORTERM", 1.10);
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

double AmerOffshoreSlipRater::rateCommissionForPeril(const AmerOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SLIP.COMMISSIONFORPERIL", 0.85);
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

double AmerOffshoreSlipRater::rateExcess(const AmerOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SLIP.EXCESS", 1.10);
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

}  // namespace qnm::pricing
