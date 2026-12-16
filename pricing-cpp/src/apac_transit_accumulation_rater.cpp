// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitAccumulationRater::ApacTransitAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit accumulation");
    }
}

double ApacTransitAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitAccumulationRater::baseRate(const ApacTransitAccumulationInput& in) const {
    const double rate = lookup("APAC_TRANSIT_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacTransitAccumulationRater::validate(const ApacTransitAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double ApacTransitAccumulationRater::rateSurcharge(const ApacTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ACCUMULATION.SURCHARGE", 1.25);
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

double ApacTransitAccumulationRater::rateReserveByClass(const ApacTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ACCUMULATION.RESERVEBYCLASS", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAccumulationRater::rateReserveByRoute(const ApacTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ACCUMULATION.RESERVEBYROUTE", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAccumulationRater::rateExcessForPeril(const ApacTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ACCUMULATION.EXCESSFORPERIL", 0.85);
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

double ApacTransitAccumulationRater::rateCommissionByAge(const ApacTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ACCUMULATION.COMMISSIONBYAGE", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAccumulationRater::rateLoadingByClass(const ApacTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ACCUMULATION.LOADINGBYCLASS", 1.10);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAccumulationRater::rateSurchargeForPeril(const ApacTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ACCUMULATION.SURCHARGEFORPERIL", 0.95);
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

double ApacTransitAccumulationRater::rateDiscountForTerm(const ApacTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ACCUMULATION.DISCOUNTFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAccumulationRater::rateReserveForPeril(const ApacTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ACCUMULATION.RESERVEFORPERIL", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAccumulationRater::rateBrokerageForPeril(const ApacTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ACCUMULATION.BROKERAGEFORPERIL", 1.00);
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

double ApacTransitAccumulationRater::rateExcessByAge(const ApacTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ACCUMULATION.EXCESSBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitAccumulationRater::rateCommission(const ApacTransitAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_ACCUMULATION.COMMISSION", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
