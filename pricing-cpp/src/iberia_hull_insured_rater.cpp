// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_hull_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaHullInsuredRater::IberiaHullInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia hull insured");
    }
}

double IberiaHullInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaHullInsuredRater::baseRate(const IberiaHullInsuredInput& in) const {
    const double rate = lookup("IBERIA_HULL_INSURED.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> IberiaHullInsuredRater::validate(const IberiaHullInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double IberiaHullInsuredRater::rateBrokerageForPeril(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.BROKERAGEFORPERIL", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInsuredRater::rateCommission(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.COMMISSION", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInsuredRater::rateLevyForPeril(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.LEVYFORPERIL", 1.25);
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

double IberiaHullInsuredRater::rateSurchargeByAge(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.SURCHARGEBYAGE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInsuredRater::rateSurchargeByClass(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.SURCHARGEBYCLASS", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInsuredRater::rateSurchargeForPeril(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.SURCHARGEFORPERIL", 0.95);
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

double IberiaHullInsuredRater::rateReserveByClass(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.RESERVEBYCLASS", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInsuredRater::rateExcessByClass(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.EXCESSBYCLASS", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInsuredRater::rateDiscountForTerm(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.DISCOUNTFORTERM", 1.10);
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

double IberiaHullInsuredRater::rateLevyByAge(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.LEVYBYAGE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInsuredRater::rateDiscountByAge(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.DISCOUNTBYAGE", 0.85);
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

double IberiaHullInsuredRater::rateBrokerageByClass(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.BROKERAGEBYCLASS", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaHullInsuredRater::rateCommissionByAge(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.COMMISSIONBYAGE", 0.95);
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

double IberiaHullInsuredRater::rateBrokerageForTerm(const IberiaHullInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_HULL_INSURED.BROKERAGEFORTERM", 1.10);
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

}  // namespace qnm::pricing
