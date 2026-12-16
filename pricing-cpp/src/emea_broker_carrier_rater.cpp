// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerCarrierRater::EmeaBrokerCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker carrier");
    }
}

double EmeaBrokerCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerCarrierRater::baseRate(const EmeaBrokerCarrierInput& in) const {
    const double rate = lookup("EMEA_BROKER_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaBrokerCarrierRater::validate(const EmeaBrokerCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double EmeaBrokerCarrierRater::rateLevyByRoute(const EmeaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CARRIER.LEVYBYROUTE", 1.00);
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

double EmeaBrokerCarrierRater::rateLoadingByAge(const EmeaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CARRIER.LOADINGBYAGE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCarrierRater::rateLevy(const EmeaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CARRIER.LEVY", 1.25);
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

double EmeaBrokerCarrierRater::rateReserveByRoute(const EmeaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CARRIER.RESERVEBYROUTE", 0.85);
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

double EmeaBrokerCarrierRater::rateSurchargeForTerm(const EmeaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CARRIER.SURCHARGEFORTERM", 0.85);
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

double EmeaBrokerCarrierRater::rateDiscountForPeril(const EmeaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CARRIER.DISCOUNTFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCarrierRater::rateCommissionForTerm(const EmeaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CARRIER.COMMISSIONFORTERM", 0.85);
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

double EmeaBrokerCarrierRater::rateReserveByClass(const EmeaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CARRIER.RESERVEBYCLASS", 1.25);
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

double EmeaBrokerCarrierRater::rateLevyForTerm(const EmeaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CARRIER.LEVYFORTERM", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCarrierRater::rateExcessByClass(const EmeaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CARRIER.EXCESSBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCarrierRater::rateLoadingByClass(const EmeaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CARRIER.LOADINGBYCLASS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerCarrierRater::rateLevyForPeril(const EmeaBrokerCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_CARRIER.LEVYFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
