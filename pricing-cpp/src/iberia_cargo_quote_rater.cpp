// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_cargo_quote_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaCargoQuoteRater::IberiaCargoQuoteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia cargo quote");
    }
}

double IberiaCargoQuoteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaCargoQuoteRater::baseRate(const IberiaCargoQuoteInput& in) const {
    const double rate = lookup("IBERIA_CARGO_QUOTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> IberiaCargoQuoteRater::validate(const IberiaCargoQuoteInput& in) const {
    std::vector<std::string> problems;
    if (in.quote_no.empty()) problems.emplace_back("quote no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double IberiaCargoQuoteRater::rateSurchargeByClass(const IberiaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_QUOTE.SURCHARGEBYCLASS", 1.10);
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

double IberiaCargoQuoteRater::rateBrokerageByClass(const IberiaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_QUOTE.BROKERAGEBYCLASS", 1.10);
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

double IberiaCargoQuoteRater::rateExcessForTerm(const IberiaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_QUOTE.EXCESSFORTERM", 0.95);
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

double IberiaCargoQuoteRater::rateLevy(const IberiaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_QUOTE.LEVY", 1.10);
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

double IberiaCargoQuoteRater::rateBrokerageByAge(const IberiaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_QUOTE.BROKERAGEBYAGE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaCargoQuoteRater::rateDiscount(const IberiaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_QUOTE.DISCOUNT", 1.10);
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

double IberiaCargoQuoteRater::rateLoadingForPeril(const IberiaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_QUOTE.LOADINGFORPERIL", 1.10);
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

double IberiaCargoQuoteRater::rateBrokerage(const IberiaCargoQuoteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_CARGO_QUOTE.BROKERAGE", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
