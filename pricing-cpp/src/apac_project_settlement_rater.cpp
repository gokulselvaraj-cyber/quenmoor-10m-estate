// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectSettlementRater::ApacProjectSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project settlement");
    }
}

double ApacProjectSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectSettlementRater::baseRate(const ApacProjectSettlementInput& in) const {
    const double rate = lookup("APAC_PROJECT_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacProjectSettlementRater::validate(const ApacProjectSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacProjectSettlementRater::rateCommissionForTerm(const ApacProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SETTLEMENT.COMMISSIONFORTERM", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectSettlementRater::rateSurchargeByClass(const ApacProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SETTLEMENT.SURCHARGEBYCLASS", 0.95);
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

double ApacProjectSettlementRater::rateSurchargeByAge(const ApacProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SETTLEMENT.SURCHARGEBYAGE", 0.95);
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

double ApacProjectSettlementRater::rateBrokerageForPeril(const ApacProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SETTLEMENT.BROKERAGEFORPERIL", 1.25);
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

double ApacProjectSettlementRater::rateLevyForTerm(const ApacProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SETTLEMENT.LEVYFORTERM", 1.25);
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

double ApacProjectSettlementRater::rateSurchargeForTerm(const ApacProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SETTLEMENT.SURCHARGEFORTERM", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectSettlementRater::rateCommissionForPeril(const ApacProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SETTLEMENT.COMMISSIONFORPERIL", 1.00);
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

double ApacProjectSettlementRater::rateExcess(const ApacProjectSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_SETTLEMENT.EXCESS", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
