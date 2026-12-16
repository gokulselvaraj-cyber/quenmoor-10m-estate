// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreSettlementRater::EmeaOffshoreSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore settlement");
    }
}

double EmeaOffshoreSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreSettlementRater::baseRate(const EmeaOffshoreSettlementInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaOffshoreSettlementRater::validate(const EmeaOffshoreSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double EmeaOffshoreSettlementRater::rateExcessByAge(const EmeaOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SETTLEMENT.EXCESSBYAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSettlementRater::rateSurchargeByAge(const EmeaOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SETTLEMENT.SURCHARGEBYAGE", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSettlementRater::rateBrokerageForPeril(const EmeaOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SETTLEMENT.BROKERAGEFORPERIL", 1.00);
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

double EmeaOffshoreSettlementRater::rateDiscountByAge(const EmeaOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SETTLEMENT.DISCOUNTBYAGE", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSettlementRater::rateReserveByAge(const EmeaOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SETTLEMENT.RESERVEBYAGE", 0.95);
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

double EmeaOffshoreSettlementRater::rateBrokerage(const EmeaOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SETTLEMENT.BROKERAGE", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSettlementRater::rateLevyByAge(const EmeaOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SETTLEMENT.LEVYBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSettlementRater::rateLoadingForTerm(const EmeaOffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SETTLEMENT.LOADINGFORTERM", 0.85);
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

}  // namespace qnm::pricing
