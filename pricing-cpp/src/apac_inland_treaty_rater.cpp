// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandTreatyRater::ApacInlandTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland treaty");
    }
}

double ApacInlandTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandTreatyRater::baseRate(const ApacInlandTreatyInput& in) const {
    const double rate = lookup("APAC_INLAND_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacInlandTreatyRater::validate(const ApacInlandTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ApacInlandTreatyRater::rateDiscount(const ApacInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TREATY.DISCOUNT", 0.95);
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

double ApacInlandTreatyRater::rateExcessForPeril(const ApacInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TREATY.EXCESSFORPERIL", 1.10);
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

double ApacInlandTreatyRater::rateReserveForTerm(const ApacInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TREATY.RESERVEFORTERM", 0.85);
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

double ApacInlandTreatyRater::rateLoadingForTerm(const ApacInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TREATY.LOADINGFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandTreatyRater::rateReserveByClass(const ApacInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TREATY.RESERVEBYCLASS", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandTreatyRater::rateDiscountByClass(const ApacInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TREATY.DISCOUNTBYCLASS", 1.00);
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

double ApacInlandTreatyRater::rateLoading(const ApacInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TREATY.LOADING", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandTreatyRater::rateBrokerageForTerm(const ApacInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TREATY.BROKERAGEFORTERM", 0.85);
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

double ApacInlandTreatyRater::rateExcessByClass(const ApacInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TREATY.EXCESSBYCLASS", 1.25);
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

double ApacInlandTreatyRater::rateSurchargeByAge(const ApacInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TREATY.SURCHARGEBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandTreatyRater::rateSurchargeForTerm(const ApacInlandTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_TREATY.SURCHARGEFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
