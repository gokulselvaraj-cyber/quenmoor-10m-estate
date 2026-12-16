// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectExcessRater::ApacProjectExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project excess");
    }
}

double ApacProjectExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectExcessRater::baseRate(const ApacProjectExcessInput& in) const {
    const double rate = lookup("APAC_PROJECT_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacProjectExcessRater::validate(const ApacProjectExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacProjectExcessRater::rateBrokerageByRoute(const ApacProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCESS.BROKERAGEBYROUTE", 0.85);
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

double ApacProjectExcessRater::rateBrokerageForPeril(const ApacProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCESS.BROKERAGEFORPERIL", 1.00);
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

double ApacProjectExcessRater::rateCommission(const ApacProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCESS.COMMISSION", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectExcessRater::rateBrokerage(const ApacProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCESS.BROKERAGE", 1.25);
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

double ApacProjectExcessRater::rateLoadingForTerm(const ApacProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCESS.LOADINGFORTERM", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectExcessRater::rateBrokerageByAge(const ApacProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCESS.BROKERAGEBYAGE", 1.25);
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

double ApacProjectExcessRater::rateExcessForTerm(const ApacProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCESS.EXCESSFORTERM", 1.10);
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

double ApacProjectExcessRater::rateDiscountByClass(const ApacProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCESS.DISCOUNTBYCLASS", 0.85);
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

double ApacProjectExcessRater::rateDiscountByRoute(const ApacProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCESS.DISCOUNTBYROUTE", 0.85);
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

double ApacProjectExcessRater::rateSurchargeByClass(const ApacProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCESS.SURCHARGEBYCLASS", 1.00);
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

double ApacProjectExcessRater::rateSurchargeForPeril(const ApacProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCESS.SURCHARGEFORPERIL", 1.00);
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

double ApacProjectExcessRater::rateBrokerageByClass(const ApacProjectExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXCESS.BROKERAGEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
