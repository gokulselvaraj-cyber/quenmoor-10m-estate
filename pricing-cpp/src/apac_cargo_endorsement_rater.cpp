// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoEndorsementRater::ApacCargoEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo endorsement");
    }
}

double ApacCargoEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoEndorsementRater::baseRate(const ApacCargoEndorsementInput& in) const {
    const double rate = lookup("APAC_CARGO_ENDORSEMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacCargoEndorsementRater::validate(const ApacCargoEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacCargoEndorsementRater::rateBrokerageByAge(const ApacCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ENDORSEMENT.BROKERAGEBYAGE", 1.00);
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

double ApacCargoEndorsementRater::rateCommission(const ApacCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ENDORSEMENT.COMMISSION", 1.25);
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

double ApacCargoEndorsementRater::rateCommissionForPeril(const ApacCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ENDORSEMENT.COMMISSIONFORPERIL", 0.95);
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

double ApacCargoEndorsementRater::rateLevyForTerm(const ApacCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ENDORSEMENT.LEVYFORTERM", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoEndorsementRater::rateDiscountForPeril(const ApacCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ENDORSEMENT.DISCOUNTFORPERIL", 0.85);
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

double ApacCargoEndorsementRater::rateLoadingByClass(const ApacCargoEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_ENDORSEMENT.LOADINGBYCLASS", 1.10);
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

}  // namespace qnm::pricing
