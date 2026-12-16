// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoContainerRater::AmerCargoContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo container");
    }
}

double AmerCargoContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoContainerRater::baseRate(const AmerCargoContainerInput& in) const {
    const double rate = lookup("AMER_CARGO_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerCargoContainerRater::validate(const AmerCargoContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double AmerCargoContainerRater::rateLoading(const AmerCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONTAINER.LOADING", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoContainerRater::rateExcessForTerm(const AmerCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONTAINER.EXCESSFORTERM", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoContainerRater::rateSurcharge(const AmerCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONTAINER.SURCHARGE", 0.95);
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

double AmerCargoContainerRater::rateCommissionForTerm(const AmerCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONTAINER.COMMISSIONFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoContainerRater::rateSurchargeByAge(const AmerCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONTAINER.SURCHARGEBYAGE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoContainerRater::rateReserveByAge(const AmerCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONTAINER.RESERVEBYAGE", 1.10);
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

double AmerCargoContainerRater::rateBrokerage(const AmerCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONTAINER.BROKERAGE", 0.85);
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

double AmerCargoContainerRater::rateExcessForPeril(const AmerCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONTAINER.EXCESSFORPERIL", 0.95);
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

double AmerCargoContainerRater::rateBrokerageForTerm(const AmerCargoContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CONTAINER.BROKERAGEFORTERM", 1.25);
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

}  // namespace qnm::pricing
