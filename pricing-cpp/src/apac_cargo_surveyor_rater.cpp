// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoSurveyorRater::ApacCargoSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo surveyor");
    }
}

double ApacCargoSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoSurveyorRater::baseRate(const ApacCargoSurveyorInput& in) const {
    const double rate = lookup("APAC_CARGO_SURVEYOR.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacCargoSurveyorRater::validate(const ApacCargoSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacCargoSurveyorRater::rateLevyByClass(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.LEVYBYCLASS", 0.85);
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

double ApacCargoSurveyorRater::rateLevyForTerm(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.LEVYFORTERM", 0.95);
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

double ApacCargoSurveyorRater::rateLevyForPeril(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.LEVYFORPERIL", 0.95);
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

double ApacCargoSurveyorRater::rateDiscountByRoute(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.DISCOUNTBYROUTE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoSurveyorRater::rateCommission(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.COMMISSION", 0.95);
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

double ApacCargoSurveyorRater::rateLevyByAge(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.LEVYBYAGE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoSurveyorRater::rateDiscount(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.DISCOUNT", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoSurveyorRater::rateDiscountByClass(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.DISCOUNTBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoSurveyorRater::rateExcessForTerm(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.EXCESSFORTERM", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoSurveyorRater::rateLoadingByAge(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.LOADINGBYAGE", 1.00);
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

double ApacCargoSurveyorRater::rateExcessForPeril(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.EXCESSFORPERIL", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoSurveyorRater::rateReserveForPeril(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.RESERVEFORPERIL", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoSurveyorRater::rateSurchargeForPeril(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.SURCHARGEFORPERIL", 1.25);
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

double ApacCargoSurveyorRater::rateExcessByRoute(const ApacCargoSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_SURVEYOR.EXCESSBYROUTE", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
