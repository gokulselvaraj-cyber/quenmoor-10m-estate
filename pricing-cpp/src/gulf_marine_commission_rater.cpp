// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_marine_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfMarineCommissionRater::GulfMarineCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf marine commission");
    }
}

double GulfMarineCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfMarineCommissionRater::baseRate(const GulfMarineCommissionInput& in) const {
    const double rate = lookup("GULF_MARINE_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> GulfMarineCommissionRater::validate(const GulfMarineCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double GulfMarineCommissionRater::rateLevyByAge(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.LEVYBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCommissionRater::rateLoadingForPeril(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.LOADINGFORPERIL", 0.85);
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

double GulfMarineCommissionRater::rateExcessForPeril(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.EXCESSFORPERIL", 1.10);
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

double GulfMarineCommissionRater::rateBrokerage(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.BROKERAGE", 0.95);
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

double GulfMarineCommissionRater::rateSurchargeByAge(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.SURCHARGEBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCommissionRater::rateBrokerageForPeril(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.BROKERAGEFORPERIL", 0.95);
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

double GulfMarineCommissionRater::rateCommissionByAge(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.COMMISSIONBYAGE", 0.85);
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

double GulfMarineCommissionRater::rateCommissionForPeril(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.COMMISSIONFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCommissionRater::rateReserveForPeril(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.RESERVEFORPERIL", 1.25);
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

double GulfMarineCommissionRater::rateBrokerageByClass(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.BROKERAGEBYCLASS", 0.95);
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

double GulfMarineCommissionRater::rateLoadingByRoute(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.LOADINGBYROUTE", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCommissionRater::rateBrokerageForTerm(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.BROKERAGEFORTERM", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfMarineCommissionRater::rateLevyByClass(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.LEVYBYCLASS", 0.85);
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

double GulfMarineCommissionRater::rateCommissionByRoute(const GulfMarineCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_MARINE_COMMISSION.COMMISSIONBYROUTE", 1.00);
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

}  // namespace qnm::pricing
