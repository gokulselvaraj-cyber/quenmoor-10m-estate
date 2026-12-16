// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsurancePremiumRater::AmerReinsurancePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance premium");
    }
}

double AmerReinsurancePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsurancePremiumRater::baseRate(const AmerReinsurancePremiumInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_PREMIUM.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> AmerReinsurancePremiumRater::validate(const AmerReinsurancePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double AmerReinsurancePremiumRater::rateLoadingByAge(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.LOADINGBYAGE", 0.95);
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

double AmerReinsurancePremiumRater::rateDiscountByAge(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.DISCOUNTBYAGE", 1.25);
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

double AmerReinsurancePremiumRater::rateCommission(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.COMMISSION", 1.10);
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

double AmerReinsurancePremiumRater::rateBrokerageByAge(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.BROKERAGEBYAGE", 0.95);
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

double AmerReinsurancePremiumRater::rateSurchargeForPeril(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.SURCHARGEFORPERIL", 1.10);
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

double AmerReinsurancePremiumRater::rateExcessForPeril(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.EXCESSFORPERIL", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePremiumRater::rateSurchargeByRoute(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.SURCHARGEBYROUTE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePremiumRater::rateReserve(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.RESERVE", 0.85);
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

double AmerReinsurancePremiumRater::rateDiscountByClass(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.DISCOUNTBYCLASS", 1.10);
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

double AmerReinsurancePremiumRater::rateLoadingByClass(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.LOADINGBYCLASS", 1.25);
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

double AmerReinsurancePremiumRater::rateSurcharge(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.SURCHARGE", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePremiumRater::rateLevy(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.LEVY", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePremiumRater::rateLevyForTerm(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.LEVYFORTERM", 1.25);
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

double AmerReinsurancePremiumRater::rateReserveForPeril(const AmerReinsurancePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PREMIUM.RESERVEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
