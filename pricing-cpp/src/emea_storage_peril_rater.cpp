// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStoragePerilRater::EmeaStoragePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage peril");
    }
}

double EmeaStoragePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStoragePerilRater::baseRate(const EmeaStoragePerilInput& in) const {
    const double rate = lookup("EMEA_STORAGE_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaStoragePerilRater::validate(const EmeaStoragePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaStoragePerilRater::rateLoadingByClass(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.LOADINGBYCLASS", 1.25);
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

double EmeaStoragePerilRater::rateSurchargeForPeril(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.SURCHARGEFORPERIL", 1.25);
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

double EmeaStoragePerilRater::rateLevyByClass(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.LEVYBYCLASS", 1.10);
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

double EmeaStoragePerilRater::rateSurchargeByClass(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.SURCHARGEBYCLASS", 1.00);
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

double EmeaStoragePerilRater::rateReserveByAge(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.RESERVEBYAGE", 1.10);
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

double EmeaStoragePerilRater::rateReserve(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.RESERVE", 1.00);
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

double EmeaStoragePerilRater::rateExcess(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.EXCESS", 0.95);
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

double EmeaStoragePerilRater::rateCommissionForPeril(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.COMMISSIONFORPERIL", 1.00);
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

double EmeaStoragePerilRater::rateReserveForPeril(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.RESERVEFORPERIL", 0.95);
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

double EmeaStoragePerilRater::rateDiscountByAge(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.DISCOUNTBYAGE", 1.25);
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

double EmeaStoragePerilRater::rateDiscountByRoute(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.DISCOUNTBYROUTE", 1.00);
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

double EmeaStoragePerilRater::rateCommissionByRoute(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.COMMISSIONBYROUTE", 1.00);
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

double EmeaStoragePerilRater::rateSurcharge(const EmeaStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_PERIL.SURCHARGE", 0.95);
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

}  // namespace qnm::pricing
