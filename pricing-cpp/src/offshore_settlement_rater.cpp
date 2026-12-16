// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreSettlementRater::OffshoreSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore settlement");
    }
}

double OffshoreSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreSettlementRater::baseRate(const OffshoreSettlementInput& in) const {
    const double rate = lookup("OFFSHORE_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> OffshoreSettlementRater::validate(const OffshoreSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double OffshoreSettlementRater::rateSurchargeByAge(const OffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SETTLEMENT.SURCHARGEBYAGE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSettlementRater::rateLevyByAge(const OffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SETTLEMENT.LEVYBYAGE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSettlementRater::rateDiscountByAge(const OffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SETTLEMENT.DISCOUNTBYAGE", 1.00);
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

double OffshoreSettlementRater::rateExcessForTerm(const OffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SETTLEMENT.EXCESSFORTERM", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSettlementRater::rateBrokerageByRoute(const OffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SETTLEMENT.BROKERAGEBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSettlementRater::rateLoadingByAge(const OffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SETTLEMENT.LOADINGBYAGE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreSettlementRater::rateCommissionByRoute(const OffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SETTLEMENT.COMMISSIONBYROUTE", 1.00);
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

double OffshoreSettlementRater::rateBrokerageForTerm(const OffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SETTLEMENT.BROKERAGEFORTERM", 1.00);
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

double OffshoreSettlementRater::rateBrokerageByAge(const OffshoreSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_SETTLEMENT.BROKERAGEBYAGE", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
