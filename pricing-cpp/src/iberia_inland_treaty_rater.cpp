// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandTreatyRater::IberiaInlandTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland treaty");
    }
}

double IberiaInlandTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandTreatyRater::baseRate(const IberiaInlandTreatyInput& in) const {
    const double rate = lookup("IBERIA_INLAND_TREATY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> IberiaInlandTreatyRater::validate(const IberiaInlandTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaInlandTreatyRater::rateExcessByClass(const IberiaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TREATY.EXCESSBYCLASS", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandTreatyRater::rateSurchargeByAge(const IberiaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TREATY.SURCHARGEBYAGE", 1.10);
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

double IberiaInlandTreatyRater::rateExcessByAge(const IberiaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TREATY.EXCESSBYAGE", 0.95);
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

double IberiaInlandTreatyRater::rateReserveByAge(const IberiaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TREATY.RESERVEBYAGE", 1.25);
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

double IberiaInlandTreatyRater::rateLevyByAge(const IberiaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TREATY.LEVYBYAGE", 1.10);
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

double IberiaInlandTreatyRater::rateLevyForPeril(const IberiaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TREATY.LEVYFORPERIL", 0.85);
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

double IberiaInlandTreatyRater::rateCommissionForPeril(const IberiaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TREATY.COMMISSIONFORPERIL", 0.95);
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

double IberiaInlandTreatyRater::rateLevy(const IberiaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TREATY.LEVY", 1.25);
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

double IberiaInlandTreatyRater::rateSurchargeForPeril(const IberiaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TREATY.SURCHARGEFORPERIL", 1.10);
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

double IberiaInlandTreatyRater::rateLevyByRoute(const IberiaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TREATY.LEVYBYROUTE", 0.85);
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

double IberiaInlandTreatyRater::rateLoading(const IberiaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TREATY.LOADING", 1.10);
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

double IberiaInlandTreatyRater::rateExcessForPeril(const IberiaInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_TREATY.EXCESSFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
