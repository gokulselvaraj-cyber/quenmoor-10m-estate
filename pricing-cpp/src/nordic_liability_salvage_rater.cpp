// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_liability_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicLiabilitySalvageRater::NordicLiabilitySalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic liability salvage");
    }
}

double NordicLiabilitySalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicLiabilitySalvageRater::baseRate(const NordicLiabilitySalvageInput& in) const {
    const double rate = lookup("NORDIC_LIABILITY_SALVAGE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicLiabilitySalvageRater::validate(const NordicLiabilitySalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicLiabilitySalvageRater::rateExcessForTerm(const NordicLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SALVAGE.EXCESSFORTERM", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySalvageRater::rateLoadingByAge(const NordicLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SALVAGE.LOADINGBYAGE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySalvageRater::rateDiscountByClass(const NordicLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SALVAGE.DISCOUNTBYCLASS", 0.95);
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

double NordicLiabilitySalvageRater::rateCommissionForPeril(const NordicLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SALVAGE.COMMISSIONFORPERIL", 1.00);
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

double NordicLiabilitySalvageRater::rateCommissionForTerm(const NordicLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SALVAGE.COMMISSIONFORTERM", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicLiabilitySalvageRater::rateCommissionByRoute(const NordicLiabilitySalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_LIABILITY_SALVAGE.COMMISSIONBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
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
