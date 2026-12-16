// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoDeductibleRater::ApacCargoDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo deductible");
    }
}

double ApacCargoDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoDeductibleRater::baseRate(const ApacCargoDeductibleInput& in) const {
    const double rate = lookup("APAC_CARGO_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacCargoDeductibleRater::validate(const ApacCargoDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacCargoDeductibleRater::rateLoading(const ApacCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEDUCTIBLE.LOADING", 0.95);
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

double ApacCargoDeductibleRater::rateSurchargeByAge(const ApacCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEDUCTIBLE.SURCHARGEBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDeductibleRater::rateReserveByAge(const ApacCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEDUCTIBLE.RESERVEBYAGE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDeductibleRater::rateCommissionForTerm(const ApacCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEDUCTIBLE.COMMISSIONFORTERM", 0.95);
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

double ApacCargoDeductibleRater::rateReserveForPeril(const ApacCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEDUCTIBLE.RESERVEFORPERIL", 1.00);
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

double ApacCargoDeductibleRater::rateSurcharge(const ApacCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEDUCTIBLE.SURCHARGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDeductibleRater::rateBrokerageForTerm(const ApacCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEDUCTIBLE.BROKERAGEFORTERM", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDeductibleRater::rateExcessByClass(const ApacCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEDUCTIBLE.EXCESSBYCLASS", 0.95);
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

double ApacCargoDeductibleRater::rateReserveByClass(const ApacCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEDUCTIBLE.RESERVEBYCLASS", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoDeductibleRater::rateCommissionByRoute(const ApacCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEDUCTIBLE.COMMISSIONBYROUTE", 0.95);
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

double ApacCargoDeductibleRater::rateLevyForTerm(const ApacCargoDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_DEDUCTIBLE.LEVYFORTERM", 1.25);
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

}  // namespace qnm::pricing
