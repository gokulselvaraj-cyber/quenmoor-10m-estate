// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_offshore_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerOffshoreSurveyorRater::AmerOffshoreSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer offshore surveyor");
    }
}

double AmerOffshoreSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerOffshoreSurveyorRater::baseRate(const AmerOffshoreSurveyorInput& in) const {
    const double rate = lookup("AMER_OFFSHORE_SURVEYOR.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> AmerOffshoreSurveyorRater::validate(const AmerOffshoreSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerOffshoreSurveyorRater::rateCommission(const AmerOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SURVEYOR.COMMISSION", 0.85);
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

double AmerOffshoreSurveyorRater::rateSurchargeByClass(const AmerOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SURVEYOR.SURCHARGEBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreSurveyorRater::rateReserveByRoute(const AmerOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SURVEYOR.RESERVEBYROUTE", 0.95);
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

double AmerOffshoreSurveyorRater::rateExcessByClass(const AmerOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SURVEYOR.EXCESSBYCLASS", 0.95);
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

double AmerOffshoreSurveyorRater::rateSurchargeForTerm(const AmerOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SURVEYOR.SURCHARGEFORTERM", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreSurveyorRater::rateLoadingByAge(const AmerOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SURVEYOR.LOADINGBYAGE", 1.00);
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

double AmerOffshoreSurveyorRater::rateReserve(const AmerOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SURVEYOR.RESERVE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreSurveyorRater::rateReserveByClass(const AmerOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SURVEYOR.RESERVEBYCLASS", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreSurveyorRater::rateReserveForTerm(const AmerOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SURVEYOR.RESERVEFORTERM", 1.10);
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

double AmerOffshoreSurveyorRater::rateExcessForTerm(const AmerOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SURVEYOR.EXCESSFORTERM", 1.00);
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

double AmerOffshoreSurveyorRater::rateBrokerageByClass(const AmerOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SURVEYOR.BROKERAGEBYCLASS", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerOffshoreSurveyorRater::rateCommissionForPeril(const AmerOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_OFFSHORE_SURVEYOR.COMMISSIONFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
