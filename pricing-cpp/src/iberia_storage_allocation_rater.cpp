// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_allocation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageAllocationRater::IberiaStorageAllocationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage allocation");
    }
}

double IberiaStorageAllocationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageAllocationRater::baseRate(const IberiaStorageAllocationInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_ALLOCATION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaStorageAllocationRater::validate(const IberiaStorageAllocationInput& in) const {
    std::vector<std::string> problems;
    if (in.allocation_no.empty()) problems.emplace_back("allocation no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double IberiaStorageAllocationRater::rateCommissionForTerm(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.COMMISSIONFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAllocationRater::rateCommissionByAge(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.COMMISSIONBYAGE", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAllocationRater::rateSurcharge(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.SURCHARGE", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAllocationRater::rateCommissionForPeril(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.COMMISSIONFORPERIL", 1.00);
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

double IberiaStorageAllocationRater::rateSurchargeForPeril(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.SURCHARGEFORPERIL", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAllocationRater::rateExcessForTerm(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.EXCESSFORTERM", 0.95);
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

double IberiaStorageAllocationRater::rateSurchargeByAge(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.SURCHARGEBYAGE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAllocationRater::rateBrokerageByAge(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.BROKERAGEBYAGE", 1.10);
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

double IberiaStorageAllocationRater::rateLevyByAge(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.LEVYBYAGE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAllocationRater::rateExcessByAge(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.EXCESSBYAGE", 1.25);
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

double IberiaStorageAllocationRater::rateCommission(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.COMMISSION", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAllocationRater::rateLoadingByRoute(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.LOADINGBYROUTE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageAllocationRater::rateSurchargeByClass(const IberiaStorageAllocationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_ALLOCATION.SURCHARGEBYCLASS", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
