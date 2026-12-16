// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerQuoteRater::NordicBrokerQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker quote");
    }
}

double NordicBrokerQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerQuoteRater::baseRate(const NordicBrokerQuoteInput& in) const {
    const double rate = lookup("NORDIC_BROKER_QUOTE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> NordicBrokerQuoteRater::validate(const NordicBrokerQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicBrokerQuoteRater::rateSurchargeForTerm(const NordicBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_QUOTE.SURCHARGEFORTERM", 1.10);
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

double NordicBrokerQuoteRater::rateDiscountByRoute(const NordicBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_QUOTE.DISCOUNTBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerQuoteRater::rateSurcharge(const NordicBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_QUOTE.SURCHARGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerQuoteRater::rateReserveForTerm(const NordicBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_QUOTE.RESERVEFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerQuoteRater::rateReserveByRoute(const NordicBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_QUOTE.RESERVEBYROUTE", 1.10);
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

double NordicBrokerQuoteRater::rateCommissionByAge(const NordicBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_QUOTE.COMMISSIONBYAGE", 1.00);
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

double NordicBrokerQuoteRater::rateReserveForPeril(const NordicBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_QUOTE.RESERVEFORPERIL", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerQuoteRater::rateExcessByClass(const NordicBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_QUOTE.EXCESSBYCLASS", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerQuoteRater::rateCommission(const NordicBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_QUOTE.COMMISSION", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerQuoteRater::rateBrokerageByRoute(const NordicBrokerQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_QUOTE.BROKERAGEBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
