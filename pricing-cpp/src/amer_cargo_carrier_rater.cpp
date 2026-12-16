// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_cargo_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerCargoCarrierRater::AmerCargoCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer cargo carrier");
    }
}

double AmerCargoCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerCargoCarrierRater::baseRate(const AmerCargoCarrierInput& in) const {
    const double rate = lookup("AMER_CARGO_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> AmerCargoCarrierRater::validate(const AmerCargoCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double AmerCargoCarrierRater::rateDiscountByClass(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.DISCOUNTBYCLASS", 1.25);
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

double AmerCargoCarrierRater::rateExcessForTerm(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.EXCESSFORTERM", 1.00);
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

double AmerCargoCarrierRater::rateLevyByClass(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.LEVYBYCLASS", 1.25);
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

double AmerCargoCarrierRater::rateBrokerageByClass(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.BROKERAGEBYCLASS", 1.00);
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

double AmerCargoCarrierRater::rateSurchargeForTerm(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.SURCHARGEFORTERM", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCarrierRater::rateReserveByRoute(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.RESERVEBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCarrierRater::rateExcess(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.EXCESS", 1.00);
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

double AmerCargoCarrierRater::rateDiscountByAge(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.DISCOUNTBYAGE", 1.25);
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

double AmerCargoCarrierRater::rateLoadingForPeril(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.LOADINGFORPERIL", 1.00);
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

double AmerCargoCarrierRater::rateDiscount(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.DISCOUNT", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCarrierRater::rateLevyByAge(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.LEVYBYAGE", 1.25);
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

double AmerCargoCarrierRater::rateDiscountForPeril(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.DISCOUNTFORPERIL", 1.10);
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

double AmerCargoCarrierRater::rateLoadingByAge(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.LOADINGBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerCargoCarrierRater::rateLevyForTerm(const AmerCargoCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_CARGO_CARRIER.LEVYFORTERM", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
