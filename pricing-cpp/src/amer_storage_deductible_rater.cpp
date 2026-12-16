// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageDeductibleRater::AmerStorageDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage deductible");
    }
}

double AmerStorageDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageDeductibleRater::baseRate(const AmerStorageDeductibleInput& in) const {
    const double rate = lookup("AMER_STORAGE_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> AmerStorageDeductibleRater::validate(const AmerStorageDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerStorageDeductibleRater::rateCommissionByRoute(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.COMMISSIONBYROUTE", 1.00);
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

double AmerStorageDeductibleRater::rateDiscountByAge(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.DISCOUNTBYAGE", 1.00);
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

double AmerStorageDeductibleRater::rateCommissionForPeril(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.COMMISSIONFORPERIL", 1.00);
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

double AmerStorageDeductibleRater::rateExcessByAge(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.EXCESSBYAGE", 1.10);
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

double AmerStorageDeductibleRater::rateBrokerageByAge(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.BROKERAGEBYAGE", 1.00);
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

double AmerStorageDeductibleRater::rateSurchargeForPeril(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.SURCHARGEFORPERIL", 1.10);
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

double AmerStorageDeductibleRater::rateLevyByClass(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.LEVYBYCLASS", 0.85);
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

double AmerStorageDeductibleRater::rateExcessForPeril(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.EXCESSFORPERIL", 1.25);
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

double AmerStorageDeductibleRater::rateSurchargeForTerm(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.SURCHARGEFORTERM", 0.85);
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

double AmerStorageDeductibleRater::rateReserveForTerm(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.RESERVEFORTERM", 1.10);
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

double AmerStorageDeductibleRater::rateReserveByClass(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.RESERVEBYCLASS", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageDeductibleRater::rateCommissionByClass(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.COMMISSIONBYCLASS", 0.95);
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

double AmerStorageDeductibleRater::rateLevy(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.LEVY", 1.10);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageDeductibleRater::rateBrokerageByRoute(const AmerStorageDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEDUCTIBLE.BROKERAGEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
