// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_currency_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilityCurrencyRater::NordicLiabilityCurrencyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability currency");
    }
}

double NordicLiabilityCurrencyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilityCurrencyRater::baseRate(const NordicLiabilityCurrencyInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_CURRENCY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicLiabilityCurrencyRater::validate(const NordicLiabilityCurrencyInput& in) const {
    std::vector<std::string> problems;
    if (in.currency_no.empty()) problems.emplace_back("currency no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double NordicLiabilityCurrencyRater::rateLevyByRoute(const NordicLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CURRENCY.LEVYBYROUTE", 1.25);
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

double NordicLiabilityCurrencyRater::rateBrokerageForPeril(const NordicLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CURRENCY.BROKERAGEFORPERIL", 1.10);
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

double NordicLiabilityCurrencyRater::rateCommissionByAge(const NordicLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CURRENCY.COMMISSIONBYAGE", 0.95);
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

double NordicLiabilityCurrencyRater::rateReserveForTerm(const NordicLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CURRENCY.RESERVEFORTERM", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilityCurrencyRater::rateSurchargeForPeril(const NordicLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CURRENCY.SURCHARGEFORPERIL", 0.85);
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

double NordicLiabilityCurrencyRater::rateSurcharge(const NordicLiabilityCurrencyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_CURRENCY.SURCHARGE", 0.85);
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

}  // namespace qnm::pricing
