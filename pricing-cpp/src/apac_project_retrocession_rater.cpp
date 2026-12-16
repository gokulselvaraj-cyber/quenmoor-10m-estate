// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectRetrocessionRater::ApacProjectRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project retrocession");
    }
}

double ApacProjectRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectRetrocessionRater::baseRate(const ApacProjectRetrocessionInput& in) const {
    const double rate = lookup("APAC_PROJECT_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacProjectRetrocessionRater::validate(const ApacProjectRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacProjectRetrocessionRater::rateCommissionByClass(const ApacProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RETROCESSION.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRetrocessionRater::rateLevyForTerm(const ApacProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RETROCESSION.LEVYFORTERM", 0.95);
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

double ApacProjectRetrocessionRater::rateCommission(const ApacProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RETROCESSION.COMMISSION", 0.95);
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

double ApacProjectRetrocessionRater::rateLevyByAge(const ApacProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RETROCESSION.LEVYBYAGE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRetrocessionRater::rateReserveByAge(const ApacProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RETROCESSION.RESERVEBYAGE", 0.95);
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

double ApacProjectRetrocessionRater::rateLevyByRoute(const ApacProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RETROCESSION.LEVYBYROUTE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectRetrocessionRater::rateExcessByRoute(const ApacProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RETROCESSION.EXCESSBYROUTE", 1.00);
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

double ApacProjectRetrocessionRater::rateLoadingForPeril(const ApacProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RETROCESSION.LOADINGFORPERIL", 0.95);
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

double ApacProjectRetrocessionRater::rateReserveByRoute(const ApacProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RETROCESSION.RESERVEBYROUTE", 1.25);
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

double ApacProjectRetrocessionRater::rateCommissionForTerm(const ApacProjectRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RETROCESSION.COMMISSIONFORTERM", 0.85);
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

}  // namespace qnm::pricing
