// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoAdjusterRater::AmerCargoAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo adjuster");
    }
}

double AmerCargoAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoAdjusterRater::baseRate(const AmerCargoAdjusterInput& in) const {
    const double rate = lookup("AMER_CARGO_ADJUSTER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> AmerCargoAdjusterRater::validate(const AmerCargoAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerCargoAdjusterRater::rateLoading(const AmerCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ADJUSTER.LOADING", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAdjusterRater::rateBrokerageByRoute(const AmerCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ADJUSTER.BROKERAGEBYROUTE", 1.00);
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

double AmerCargoAdjusterRater::rateSurcharge(const AmerCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ADJUSTER.SURCHARGE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAdjusterRater::rateReserveByRoute(const AmerCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ADJUSTER.RESERVEBYROUTE", 0.95);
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

double AmerCargoAdjusterRater::rateBrokerageByAge(const AmerCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ADJUSTER.BROKERAGEBYAGE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAdjusterRater::rateReserveByAge(const AmerCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ADJUSTER.RESERVEBYAGE", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAdjusterRater::rateReserveForTerm(const AmerCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ADJUSTER.RESERVEFORTERM", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoAdjusterRater::rateLoadingByRoute(const AmerCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ADJUSTER.LOADINGBYROUTE", 0.95);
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

double AmerCargoAdjusterRater::rateBrokerageForPeril(const AmerCargoAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_ADJUSTER.BROKERAGEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
