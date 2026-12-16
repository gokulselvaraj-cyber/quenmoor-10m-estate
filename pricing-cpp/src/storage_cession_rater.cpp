// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageCessionRater::StorageCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage cession");
    }
}

double StorageCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageCessionRater::baseRate(const StorageCessionInput& in) const {
    const double rate = lookup("STORAGE_CESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> StorageCessionRater::validate(const StorageCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double StorageCessionRater::rateExcess(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.EXCESS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCessionRater::rateReserveByAge(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.RESERVEBYAGE", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCessionRater::rateSurchargeForTerm(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.SURCHARGEFORTERM", 1.00);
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

double StorageCessionRater::rateLoadingForPeril(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.LOADINGFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCessionRater::rateBrokerageForPeril(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.BROKERAGEFORPERIL", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCessionRater::rateLevyByClass(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.LEVYBYCLASS", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCessionRater::rateExcessByRoute(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.EXCESSBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCessionRater::rateDiscountByRoute(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.DISCOUNTBYROUTE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCessionRater::rateExcessByAge(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.EXCESSBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCessionRater::rateDiscountForPeril(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.DISCOUNTFORPERIL", 1.10);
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

double StorageCessionRater::rateCommissionByRoute(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.COMMISSIONBYROUTE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCessionRater::rateExcessByClass(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.EXCESSBYCLASS", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCessionRater::rateDiscountByClass(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.DISCOUNTBYCLASS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageCessionRater::rateLevyForPeril(const StorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_CESSION.LEVYFORPERIL", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
