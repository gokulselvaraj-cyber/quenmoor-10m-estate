// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_surveyor_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreSurveyorRater::ApacOffshoreSurveyorRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore surveyor");
    }
}

double ApacOffshoreSurveyorRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreSurveyorRater::baseRate(const ApacOffshoreSurveyorInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_SURVEYOR.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacOffshoreSurveyorRater::validate(const ApacOffshoreSurveyorInput& in) const {
    std::vector<std::string> problems;
    if (in.surveyor_no.empty()) problems.emplace_back("surveyor no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double ApacOffshoreSurveyorRater::rateCommission(const ApacOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SURVEYOR.COMMISSION", 0.85);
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

double ApacOffshoreSurveyorRater::rateCommissionForTerm(const ApacOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SURVEYOR.COMMISSIONFORTERM", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSurveyorRater::rateDiscountForPeril(const ApacOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SURVEYOR.DISCOUNTFORPERIL", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSurveyorRater::rateDiscountByRoute(const ApacOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SURVEYOR.DISCOUNTBYROUTE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSurveyorRater::rateBrokerageByClass(const ApacOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SURVEYOR.BROKERAGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSurveyorRater::rateLoadingForTerm(const ApacOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SURVEYOR.LOADINGFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSurveyorRater::rateBrokerageByAge(const ApacOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SURVEYOR.BROKERAGEBYAGE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSurveyorRater::rateSurchargeByClass(const ApacOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SURVEYOR.SURCHARGEBYCLASS", 1.00);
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

double ApacOffshoreSurveyorRater::rateReserveByRoute(const ApacOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SURVEYOR.RESERVEBYROUTE", 0.85);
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

double ApacOffshoreSurveyorRater::rateLevyByClass(const ApacOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SURVEYOR.LEVYBYCLASS", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSurveyorRater::rateLoadingByRoute(const ApacOffshoreSurveyorInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SURVEYOR.LOADINGBYROUTE", 0.85);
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

}  // namespace qnm::pricing
