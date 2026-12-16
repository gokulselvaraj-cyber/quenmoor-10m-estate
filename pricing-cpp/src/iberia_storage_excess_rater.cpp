// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageExcessRater::IberiaStorageExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage excess");
    }
}

double IberiaStorageExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageExcessRater::baseRate(const IberiaStorageExcessInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_EXCESS.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> IberiaStorageExcessRater::validate(const IberiaStorageExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double IberiaStorageExcessRater::rateBrokerageByClass(const IberiaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXCESS.BROKERAGEBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExcessRater::rateBrokerageForPeril(const IberiaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXCESS.BROKERAGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExcessRater::rateExcessForTerm(const IberiaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXCESS.EXCESSFORTERM", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageExcessRater::rateBrokerageForTerm(const IberiaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXCESS.BROKERAGEFORTERM", 1.00);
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

double IberiaStorageExcessRater::rateLoadingForPeril(const IberiaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXCESS.LOADINGFORPERIL", 1.10);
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

double IberiaStorageExcessRater::rateReserve(const IberiaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXCESS.RESERVE", 1.25);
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

double IberiaStorageExcessRater::rateLoadingByRoute(const IberiaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXCESS.LOADINGBYROUTE", 1.10);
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

double IberiaStorageExcessRater::rateBrokerageByAge(const IberiaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXCESS.BROKERAGEBYAGE", 1.25);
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

double IberiaStorageExcessRater::rateReserveForPeril(const IberiaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXCESS.RESERVEFORPERIL", 0.85);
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

double IberiaStorageExcessRater::rateCommissionForTerm(const IberiaStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_EXCESS.COMMISSIONFORTERM", 0.95);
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

}  // namespace qnm::pricing
