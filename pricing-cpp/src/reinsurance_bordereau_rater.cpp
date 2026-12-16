// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceBordereauRater::ReinsuranceBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance bordereau");
    }
}

double ReinsuranceBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceBordereauRater::baseRate(const ReinsuranceBordereauInput& in) const {
    const double rate = lookup("REINSURANCE_BORDEREAU.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ReinsuranceBordereauRater::validate(const ReinsuranceBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ReinsuranceBordereauRater::rateBrokerageForPeril(const ReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_BORDEREAU.BROKERAGEFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceBordereauRater::rateLoadingByClass(const ReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_BORDEREAU.LOADINGBYCLASS", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceBordereauRater::rateSurcharge(const ReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_BORDEREAU.SURCHARGE", 1.10);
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

double ReinsuranceBordereauRater::rateSurchargeByClass(const ReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_BORDEREAU.SURCHARGEBYCLASS", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceBordereauRater::rateExcess(const ReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_BORDEREAU.EXCESS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceBordereauRater::rateReserve(const ReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_BORDEREAU.RESERVE", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceBordereauRater::rateDiscountByAge(const ReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_BORDEREAU.DISCOUNTBYAGE", 1.10);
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

double ReinsuranceBordereauRater::rateExcessForPeril(const ReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_BORDEREAU.EXCESSFORPERIL", 1.25);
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

double ReinsuranceBordereauRater::rateDiscount(const ReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_BORDEREAU.DISCOUNT", 1.00);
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

double ReinsuranceBordereauRater::rateLevy(const ReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_BORDEREAU.LEVY", 1.10);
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

double ReinsuranceBordereauRater::rateLevyByRoute(const ReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_BORDEREAU.LEVYBYROUTE", 1.10);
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

double ReinsuranceBordereauRater::rateDiscountByClass(const ReinsuranceBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_BORDEREAU.DISCOUNTBYCLASS", 0.95);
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

}  // namespace qnm::pricing
