// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageInstalmentRater::EmeaStorageInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage instalment");
    }
}

double EmeaStorageInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageInstalmentRater::baseRate(const EmeaStorageInstalmentInput& in) const {
    const double rate = lookup("EMEA_STORAGE_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaStorageInstalmentRater::validate(const EmeaStorageInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double EmeaStorageInstalmentRater::rateDiscountByRoute(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.DISCOUNTBYROUTE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageInstalmentRater::rateSurchargeForPeril(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.SURCHARGEFORPERIL", 0.85);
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

double EmeaStorageInstalmentRater::rateReserveByClass(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.RESERVEBYCLASS", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageInstalmentRater::rateLoadingForPeril(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.LOADINGFORPERIL", 0.85);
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

double EmeaStorageInstalmentRater::rateCommissionForPeril(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.COMMISSIONFORPERIL", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageInstalmentRater::rateCommissionByAge(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.COMMISSIONBYAGE", 1.00);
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

double EmeaStorageInstalmentRater::rateExcessForPeril(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.EXCESSFORPERIL", 1.00);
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

double EmeaStorageInstalmentRater::rateReserveForPeril(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.RESERVEFORPERIL", 1.25);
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

double EmeaStorageInstalmentRater::rateDiscountForPeril(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.DISCOUNTFORPERIL", 1.10);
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

double EmeaStorageInstalmentRater::rateBrokerageForPeril(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.BROKERAGEFORPERIL", 0.85);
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

double EmeaStorageInstalmentRater::rateSurchargeByRoute(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.SURCHARGEBYROUTE", 1.25);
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

double EmeaStorageInstalmentRater::rateLoading(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.LOADING", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageInstalmentRater::rateReserveByAge(const EmeaStorageInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_INSTALMENT.RESERVEBYAGE", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
