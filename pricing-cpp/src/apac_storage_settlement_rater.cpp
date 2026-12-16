// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageSettlementRater::ApacStorageSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage settlement");
    }
}

double ApacStorageSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageSettlementRater::baseRate(const ApacStorageSettlementInput& in) const {
    const double rate = lookup("APAC_STORAGE_SETTLEMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacStorageSettlementRater::validate(const ApacStorageSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacStorageSettlementRater::rateReserveByAge(const ApacStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SETTLEMENT.RESERVEBYAGE", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageSettlementRater::rateCommissionByRoute(const ApacStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SETTLEMENT.COMMISSIONBYROUTE", 0.95);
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

double ApacStorageSettlementRater::rateBrokerage(const ApacStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SETTLEMENT.BROKERAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageSettlementRater::rateSurchargeForTerm(const ApacStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SETTLEMENT.SURCHARGEFORTERM", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageSettlementRater::rateLevyForTerm(const ApacStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SETTLEMENT.LEVYFORTERM", 1.25);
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

double ApacStorageSettlementRater::rateLevyByAge(const ApacStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SETTLEMENT.LEVYBYAGE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageSettlementRater::rateLoadingByClass(const ApacStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SETTLEMENT.LOADINGBYCLASS", 0.95);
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

double ApacStorageSettlementRater::rateCommissionByAge(const ApacStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SETTLEMENT.COMMISSIONBYAGE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageSettlementRater::rateBrokerageForTerm(const ApacStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SETTLEMENT.BROKERAGEFORTERM", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageSettlementRater::rateDiscountByRoute(const ApacStorageSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_SETTLEMENT.DISCOUNTBYROUTE", 1.00);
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

}  // namespace qnm::pricing
