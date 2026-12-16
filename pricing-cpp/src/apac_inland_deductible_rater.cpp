// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandDeductibleRater::ApacInlandDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland deductible");
    }
}

double ApacInlandDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandDeductibleRater::baseRate(const ApacInlandDeductibleInput& in) const {
    const double rate = lookup("APAC_INLAND_DEDUCTIBLE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacInlandDeductibleRater::validate(const ApacInlandDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacInlandDeductibleRater::rateBrokerageByAge(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.BROKERAGEBYAGE", 1.25);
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

double ApacInlandDeductibleRater::rateDiscountForTerm(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.DISCOUNTFORTERM", 1.25);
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

double ApacInlandDeductibleRater::rateReserveByClass(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.RESERVEBYCLASS", 1.00);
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

double ApacInlandDeductibleRater::rateBrokerageForPeril(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.BROKERAGEFORPERIL", 0.95);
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

double ApacInlandDeductibleRater::rateDiscount(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.DISCOUNT", 0.85);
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

double ApacInlandDeductibleRater::rateCommissionForPeril(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.COMMISSIONFORPERIL", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDeductibleRater::rateSurchargeByRoute(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.SURCHARGEBYROUTE", 1.25);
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

double ApacInlandDeductibleRater::rateExcessByRoute(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.EXCESSBYROUTE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDeductibleRater::rateExcessForPeril(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.EXCESSFORPERIL", 0.85);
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

double ApacInlandDeductibleRater::rateExcessByClass(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.EXCESSBYCLASS", 1.00);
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

double ApacInlandDeductibleRater::rateCommission(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.COMMISSION", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDeductibleRater::rateLevyByClass(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.LEVYBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandDeductibleRater::rateDiscountForPeril(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.DISCOUNTFORPERIL", 0.85);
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

double ApacInlandDeductibleRater::rateBrokerageForTerm(const ApacInlandDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_DEDUCTIBLE.BROKERAGEFORTERM", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
