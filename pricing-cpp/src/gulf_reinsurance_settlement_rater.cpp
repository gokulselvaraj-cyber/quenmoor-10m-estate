// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_settlement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceSettlementRater::GulfReinsuranceSettlementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance settlement");
    }
}

double GulfReinsuranceSettlementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceSettlementRater::baseRate(const GulfReinsuranceSettlementInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_SETTLEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> GulfReinsuranceSettlementRater::validate(const GulfReinsuranceSettlementInput& in) const {
    std::vector<std::string> problems;
    if (in.settlement_no.empty()) problems.emplace_back("settlement no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double GulfReinsuranceSettlementRater::rateLevyByRoute(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.LEVYBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateCommission(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.COMMISSION", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateExcessByClass(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.EXCESSBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateExcess(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.EXCESS", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateLoadingForTerm(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.LOADINGFORTERM", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateLoading(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.LOADING", 0.85);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateReserveByRoute(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.RESERVEBYROUTE", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateLevyByClass(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.LEVYBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateSurchargeForPeril(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.SURCHARGEFORPERIL", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateBrokerage(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.BROKERAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateReserveByAge(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.RESERVEBYAGE", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateSurchargeForTerm(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.SURCHARGEFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateReserveByClass(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.RESERVEBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceSettlementRater::rateLevy(const GulfReinsuranceSettlementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_SETTLEMENT.LEVY", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
