// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerCarrierRater::AmerBrokerCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker carrier");
    }
}

double AmerBrokerCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerCarrierRater::baseRate(const AmerBrokerCarrierInput& in) const {
    const double rate = lookup("AMER_BROKER_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerBrokerCarrierRater::validate(const AmerBrokerCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerBrokerCarrierRater::rateSurchargeForTerm(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.SURCHARGEFORTERM", 1.10);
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

double AmerBrokerCarrierRater::rateLevyForTerm(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.LEVYFORTERM", 1.10);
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

double AmerBrokerCarrierRater::rateDiscount(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.DISCOUNT", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCarrierRater::rateBrokerage(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.BROKERAGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCarrierRater::rateLoadingByClass(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.LOADINGBYCLASS", 0.85);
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

double AmerBrokerCarrierRater::rateSurchargeByAge(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.SURCHARGEBYAGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCarrierRater::rateExcessForPeril(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.EXCESSFORPERIL", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCarrierRater::rateLoadingByAge(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.LOADINGBYAGE", 0.85);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCarrierRater::rateCommissionForPeril(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.COMMISSIONFORPERIL", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCarrierRater::rateCommissionByClass(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.COMMISSIONBYCLASS", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerCarrierRater::rateLevyByClass(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.LEVYBYCLASS", 1.00);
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

double AmerBrokerCarrierRater::rateReserveForPeril(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.RESERVEFORPERIL", 0.95);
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

double AmerBrokerCarrierRater::rateExcessByClass(const AmerBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_CARRIER.EXCESSBYCLASS", 1.00);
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
