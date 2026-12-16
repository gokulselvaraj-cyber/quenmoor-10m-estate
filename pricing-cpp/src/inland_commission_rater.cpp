// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/inland_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

InlandCommissionRater::InlandCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for inland commission");
    }
}

double InlandCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double InlandCommissionRater::baseRate(const InlandCommissionInput& in) const {
    const double rate = lookup("INLAND_COMMISSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> InlandCommissionRater::validate(const InlandCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double InlandCommissionRater::rateBrokerageForPeril(const InlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COMMISSION.BROKERAGEFORPERIL", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCommissionRater::rateExcessForPeril(const InlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COMMISSION.EXCESSFORPERIL", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCommissionRater::rateReserveForPeril(const InlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COMMISSION.RESERVEFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCommissionRater::rateLoadingByClass(const InlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COMMISSION.LOADINGBYCLASS", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCommissionRater::rateLevy(const InlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COMMISSION.LEVY", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCommissionRater::rateSurchargeForPeril(const InlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COMMISSION.SURCHARGEFORPERIL", 1.10);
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

double InlandCommissionRater::rateCommission(const InlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COMMISSION.COMMISSION", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double InlandCommissionRater::rateCommissionByClass(const InlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COMMISSION.COMMISSIONBYCLASS", 1.00);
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

double InlandCommissionRater::rateDiscountForPeril(const InlandCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("INLAND_COMMISSION.DISCOUNTFORPERIL", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
