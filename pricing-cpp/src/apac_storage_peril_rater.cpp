// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStoragePerilRater::ApacStoragePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage peril");
    }
}

double ApacStoragePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStoragePerilRater::baseRate(const ApacStoragePerilInput& in) const {
    const double rate = lookup("APAC_STORAGE_PERIL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacStoragePerilRater::validate(const ApacStoragePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacStoragePerilRater::rateLoadingByRoute(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.LOADINGBYROUTE", 1.00);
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

double ApacStoragePerilRater::rateBrokerage(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.BROKERAGE", 1.25);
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

double ApacStoragePerilRater::rateCommissionByAge(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.COMMISSIONBYAGE", 1.10);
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

double ApacStoragePerilRater::rateDiscount(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.DISCOUNT", 1.00);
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

double ApacStoragePerilRater::rateSurchargeByClass(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.SURCHARGEBYCLASS", 0.85);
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

double ApacStoragePerilRater::rateLevyByAge(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.LEVYBYAGE", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePerilRater::rateDiscountByRoute(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.DISCOUNTBYROUTE", 1.10);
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

double ApacStoragePerilRater::rateSurchargeByRoute(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.SURCHARGEBYROUTE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePerilRater::rateLoading(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.LOADING", 0.95);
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

double ApacStoragePerilRater::rateLevyForTerm(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.LEVYFORTERM", 1.10);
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

double ApacStoragePerilRater::rateExcessForTerm(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.EXCESSFORTERM", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePerilRater::rateCommissionByRoute(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.COMMISSIONBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePerilRater::rateBrokerageForPeril(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.BROKERAGEFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePerilRater::rateReserveForPeril(const ApacStoragePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PERIL.RESERVEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
