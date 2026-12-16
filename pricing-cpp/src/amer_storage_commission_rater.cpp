// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageCommissionRater::AmerStorageCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage commission");
    }
}

double AmerStorageCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageCommissionRater::baseRate(const AmerStorageCommissionInput& in) const {
    const double rate = lookup("AMER_STORAGE_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerStorageCommissionRater::validate(const AmerStorageCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerStorageCommissionRater::rateDiscountByClass(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.DISCOUNTBYCLASS", 1.10);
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

double AmerStorageCommissionRater::rateExcessByAge(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.EXCESSBYAGE", 1.25);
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

double AmerStorageCommissionRater::rateCommissionByRoute(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.COMMISSIONBYROUTE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCommissionRater::rateReserveForPeril(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.RESERVEFORPERIL", 0.85);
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

double AmerStorageCommissionRater::rateBrokerageForPeril(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.BROKERAGEFORPERIL", 1.00);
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

double AmerStorageCommissionRater::rateBrokerageByClass(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.BROKERAGEBYCLASS", 0.95);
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

double AmerStorageCommissionRater::rateExcessForTerm(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.EXCESSFORTERM", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageCommissionRater::rateBrokerageByAge(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.BROKERAGEBYAGE", 1.25);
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

double AmerStorageCommissionRater::rateDiscountByAge(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.DISCOUNTBYAGE", 0.85);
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

double AmerStorageCommissionRater::rateDiscountForPeril(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.DISCOUNTFORPERIL", 1.10);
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

double AmerStorageCommissionRater::rateLoadingByClass(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.LOADINGBYCLASS", 0.85);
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

double AmerStorageCommissionRater::rateSurchargeByClass(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.SURCHARGEBYCLASS", 1.25);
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

double AmerStorageCommissionRater::rateDiscountForTerm(const AmerStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_COMMISSION.DISCOUNTFORTERM", 0.85);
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

}  // namespace qnm::pricing
