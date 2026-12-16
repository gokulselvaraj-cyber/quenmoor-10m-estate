// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_marine_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaMarineInsuredRater::IberiaMarineInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia marine insured");
    }
}

double IberiaMarineInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaMarineInsuredRater::baseRate(const IberiaMarineInsuredInput& in) const {
    const double rate = lookup("IBERIA_MARINE_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaMarineInsuredRater::validate(const IberiaMarineInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaMarineInsuredRater::rateExcessForTerm(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.EXCESSFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineInsuredRater::rateReserveForPeril(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.RESERVEFORPERIL", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineInsuredRater::rateLevyForPeril(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.LEVYFORPERIL", 0.95);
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

double IberiaMarineInsuredRater::rateReserveByClass(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.RESERVEBYCLASS", 1.00);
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

double IberiaMarineInsuredRater::rateSurchargeByAge(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.SURCHARGEBYAGE", 0.95);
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

double IberiaMarineInsuredRater::rateLoadingForPeril(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.LOADINGFORPERIL", 0.95);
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

double IberiaMarineInsuredRater::rateSurchargeForTerm(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.SURCHARGEFORTERM", 0.95);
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

double IberiaMarineInsuredRater::rateBrokerageByRoute(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.BROKERAGEBYROUTE", 0.85);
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

double IberiaMarineInsuredRater::rateSurchargeByClass(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.SURCHARGEBYCLASS", 1.00);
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

double IberiaMarineInsuredRater::rateReserveByRoute(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.RESERVEBYROUTE", 1.25);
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

double IberiaMarineInsuredRater::rateBrokerageByAge(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.BROKERAGEBYAGE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineInsuredRater::rateCommissionForPeril(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.COMMISSIONFORPERIL", 1.00);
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

double IberiaMarineInsuredRater::rateBrokerageForTerm(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.BROKERAGEFORTERM", 0.85);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaMarineInsuredRater::rateDiscountForTerm(const IberiaMarineInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_MARINE_INSURED.DISCOUNTFORTERM", 0.85);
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

}  // namespace qnm::pricing
