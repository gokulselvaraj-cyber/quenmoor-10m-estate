// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitInsuredRater::IberiaTransitInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit insured");
    }
}

double IberiaTransitInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitInsuredRater::baseRate(const IberiaTransitInsuredInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaTransitInsuredRater::validate(const IberiaTransitInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double IberiaTransitInsuredRater::rateLevyByRoute(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.LEVYBYROUTE", 0.95);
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

double IberiaTransitInsuredRater::rateCommissionForTerm(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.COMMISSIONFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInsuredRater::rateDiscountByClass(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.DISCOUNTBYCLASS", 1.00);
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

double IberiaTransitInsuredRater::rateCommissionByClass(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.COMMISSIONBYCLASS", 0.95);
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

double IberiaTransitInsuredRater::rateBrokerageForPeril(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.BROKERAGEFORPERIL", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInsuredRater::rateCommissionByRoute(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.COMMISSIONBYROUTE", 0.85);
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

double IberiaTransitInsuredRater::rateExcessForTerm(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.EXCESSFORTERM", 1.10);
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

double IberiaTransitInsuredRater::rateBrokerageByRoute(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.BROKERAGEBYROUTE", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInsuredRater::rateBrokerageForTerm(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.BROKERAGEFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInsuredRater::rateSurchargeByRoute(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.SURCHARGEBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInsuredRater::rateExcess(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.EXCESS", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitInsuredRater::rateLoadingByRoute(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.LOADINGBYROUTE", 1.10);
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

double IberiaTransitInsuredRater::rateSurchargeForTerm(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.SURCHARGEFORTERM", 0.85);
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

double IberiaTransitInsuredRater::rateSurchargeForPeril(const IberiaTransitInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_INSURED.SURCHARGEFORPERIL", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
