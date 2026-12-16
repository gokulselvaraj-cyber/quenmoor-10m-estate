// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandDeductibleRater::InlandDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland deductible");
    }
}

double InlandDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandDeductibleRater::baseRate(const InlandDeductibleInput& in) const {
    const double rate = lookup("INLAND_DEDUCTIBLE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> InlandDeductibleRater::validate(const InlandDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double InlandDeductibleRater::rateLoadingByClass(const InlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEDUCTIBLE.LOADINGBYCLASS", 0.95);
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

double InlandDeductibleRater::rateLevyForPeril(const InlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEDUCTIBLE.LEVYFORPERIL", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandDeductibleRater::rateCommissionByRoute(const InlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEDUCTIBLE.COMMISSIONBYROUTE", 1.25);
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

double InlandDeductibleRater::rateSurchargeByRoute(const InlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEDUCTIBLE.SURCHARGEBYROUTE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandDeductibleRater::rateExcessByAge(const InlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEDUCTIBLE.EXCESSBYAGE", 1.10);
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

double InlandDeductibleRater::rateCommissionByClass(const InlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEDUCTIBLE.COMMISSIONBYCLASS", 1.10);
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

double InlandDeductibleRater::rateSurchargeForTerm(const InlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEDUCTIBLE.SURCHARGEFORTERM", 1.10);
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

double InlandDeductibleRater::rateSurcharge(const InlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEDUCTIBLE.SURCHARGE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandDeductibleRater::rateExcess(const InlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEDUCTIBLE.EXCESS", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandDeductibleRater::rateDiscount(const InlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEDUCTIBLE.DISCOUNT", 1.10);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandDeductibleRater::rateSurchargeByAge(const InlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEDUCTIBLE.SURCHARGEBYAGE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandDeductibleRater::rateLevyByRoute(const InlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_DEDUCTIBLE.LEVYBYROUTE", 0.85);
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

}  // namespace qnm::pricing
