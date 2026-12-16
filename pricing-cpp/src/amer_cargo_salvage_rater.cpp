// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoSalvageRater::AmerCargoSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo salvage");
    }
}

double AmerCargoSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoSalvageRater::baseRate(const AmerCargoSalvageInput& in) const {
    const double rate = lookup("AMER_CARGO_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> AmerCargoSalvageRater::validate(const AmerCargoSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerCargoSalvageRater::rateCommissionByClass(const AmerCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SALVAGE.COMMISSIONBYCLASS", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoSalvageRater::rateCommissionByAge(const AmerCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SALVAGE.COMMISSIONBYAGE", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoSalvageRater::rateReserveByRoute(const AmerCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SALVAGE.RESERVEBYROUTE", 1.00);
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

double AmerCargoSalvageRater::rateLoadingByRoute(const AmerCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SALVAGE.LOADINGBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoSalvageRater::rateBrokerageByAge(const AmerCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SALVAGE.BROKERAGEBYAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoSalvageRater::rateSurcharge(const AmerCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SALVAGE.SURCHARGE", 1.10);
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

double AmerCargoSalvageRater::rateLoadingForPeril(const AmerCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SALVAGE.LOADINGFORPERIL", 1.10);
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

double AmerCargoSalvageRater::rateLoadingByClass(const AmerCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SALVAGE.LOADINGBYCLASS", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoSalvageRater::rateSurchargeByRoute(const AmerCargoSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_SALVAGE.SURCHARGEBYROUTE", 0.85);
    if (in.net_amount > 50000) {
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
