// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerInsuredRater::AmerBrokerInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker insured");
    }
}

double AmerBrokerInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerInsuredRater::baseRate(const AmerBrokerInsuredInput& in) const {
    const double rate = lookup("AMER_BROKER_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> AmerBrokerInsuredRater::validate(const AmerBrokerInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerBrokerInsuredRater::rateDiscountByAge(const AmerBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSURED.DISCOUNTBYAGE", 1.25);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInsuredRater::rateSurchargeByAge(const AmerBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSURED.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInsuredRater::rateReserveForPeril(const AmerBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSURED.RESERVEFORPERIL", 1.25);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInsuredRater::rateDiscountForPeril(const AmerBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSURED.DISCOUNTFORPERIL", 0.85);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInsuredRater::rateLoading(const AmerBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSURED.LOADING", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInsuredRater::rateReserveByClass(const AmerBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSURED.RESERVEBYCLASS", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInsuredRater::rateReserveForTerm(const AmerBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSURED.RESERVEFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInsuredRater::rateLevyByClass(const AmerBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSURED.LEVYBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInsuredRater::rateCommissionByClass(const AmerBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSURED.COMMISSIONBYCLASS", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerInsuredRater::rateExcessByAge(const AmerBrokerInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_INSURED.EXCESSBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
