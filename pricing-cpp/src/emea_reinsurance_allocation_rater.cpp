// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceAllocationRater::EmeaReinsuranceAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance allocation");
    }
}

double EmeaReinsuranceAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceAllocationRater::baseRate(const EmeaReinsuranceAllocationInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_ALLOCATION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaReinsuranceAllocationRater::validate(const EmeaReinsuranceAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaReinsuranceAllocationRater::rateLevyForTerm(const EmeaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ALLOCATION.LEVYFORTERM", 0.95);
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

double EmeaReinsuranceAllocationRater::rateSurchargeByAge(const EmeaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ALLOCATION.SURCHARGEBYAGE", 1.00);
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

double EmeaReinsuranceAllocationRater::rateExcessByAge(const EmeaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ALLOCATION.EXCESSBYAGE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAllocationRater::rateLoadingByAge(const EmeaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ALLOCATION.LOADINGBYAGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAllocationRater::rateDiscountByClass(const EmeaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ALLOCATION.DISCOUNTBYCLASS", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAllocationRater::rateReserveForTerm(const EmeaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ALLOCATION.RESERVEFORTERM", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAllocationRater::rateCommission(const EmeaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ALLOCATION.COMMISSION", 1.10);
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

double EmeaReinsuranceAllocationRater::rateCommissionForTerm(const EmeaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ALLOCATION.COMMISSIONFORTERM", 0.95);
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

double EmeaReinsuranceAllocationRater::rateBrokerageByRoute(const EmeaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ALLOCATION.BROKERAGEBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceAllocationRater::rateSurcharge(const EmeaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ALLOCATION.SURCHARGE", 0.95);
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

double EmeaReinsuranceAllocationRater::rateDiscount(const EmeaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ALLOCATION.DISCOUNT", 0.85);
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

double EmeaReinsuranceAllocationRater::rateDiscountForPeril(const EmeaReinsuranceAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_ALLOCATION.DISCOUNTFORPERIL", 1.10);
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
