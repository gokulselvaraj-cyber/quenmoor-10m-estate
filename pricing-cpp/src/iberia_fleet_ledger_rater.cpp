// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_fleet_ledger_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaFleetLedgerRater::IberiaFleetLedgerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia fleet ledger");
    }
}

double IberiaFleetLedgerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaFleetLedgerRater::baseRate(const IberiaFleetLedgerInput& in) const {
    const double rate = lookup("IBERIA_FLEET_LEDGER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaFleetLedgerRater::validate(const IberiaFleetLedgerInput& in) const {
    std::vector<std::string> problems;
    if (in.ledger_no.empty()) problems.emplace_back("ledger no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double IberiaFleetLedgerRater::rateDiscountByRoute(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.DISCOUNTBYROUTE", 0.85);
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

double IberiaFleetLedgerRater::rateCommissionByClass(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.COMMISSIONBYCLASS", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLedgerRater::rateSurchargeByClass(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.SURCHARGEBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLedgerRater::rateBrokerageForTerm(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.BROKERAGEFORTERM", 0.95);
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

double IberiaFleetLedgerRater::rateReserveForPeril(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.RESERVEFORPERIL", 1.00);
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

double IberiaFleetLedgerRater::rateLoadingForPeril(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.LOADINGFORPERIL", 1.25);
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

double IberiaFleetLedgerRater::rateBrokerageByAge(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.BROKERAGEBYAGE", 1.00);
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

double IberiaFleetLedgerRater::rateDiscountByClass(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.DISCOUNTBYCLASS", 1.25);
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

double IberiaFleetLedgerRater::rateLoadingByAge(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.LOADINGBYAGE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLedgerRater::rateExcessForPeril(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.EXCESSFORPERIL", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLedgerRater::rateReserveByClass(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.RESERVEBYCLASS", 1.10);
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

double IberiaFleetLedgerRater::rateReserveByAge(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.RESERVEBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaFleetLedgerRater::rateSurchargeForPeril(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.SURCHARGEFORPERIL", 1.25);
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

double IberiaFleetLedgerRater::rateLevyForPeril(const IberiaFleetLedgerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_FLEET_LEDGER.LEVYFORPERIL", 1.25);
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
