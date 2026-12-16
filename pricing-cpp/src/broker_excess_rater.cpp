// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerExcessRater::BrokerExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker excess");
    }
}

double BrokerExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerExcessRater::baseRate(const BrokerExcessInput& in) const {
    const double rate = lookup("BROKER_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> BrokerExcessRater::validate(const BrokerExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double BrokerExcessRater::rateLevyForTerm(const BrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCESS.LEVYFORTERM", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExcessRater::rateReserveByRoute(const BrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCESS.RESERVEBYROUTE", 1.00);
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

double BrokerExcessRater::rateDiscount(const BrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCESS.DISCOUNT", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExcessRater::rateExcessByRoute(const BrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCESS.EXCESSBYROUTE", 1.25);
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

double BrokerExcessRater::rateBrokerageByAge(const BrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCESS.BROKERAGEBYAGE", 1.10);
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

double BrokerExcessRater::rateCommissionByAge(const BrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCESS.COMMISSIONBYAGE", 1.25);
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

double BrokerExcessRater::rateReserveForTerm(const BrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCESS.RESERVEFORTERM", 0.85);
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

double BrokerExcessRater::rateExcessForPeril(const BrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCESS.EXCESSFORPERIL", 0.95);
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

double BrokerExcessRater::rateDiscountByClass(const BrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCESS.DISCOUNTBYCLASS", 0.95);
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

double BrokerExcessRater::rateExcessByAge(const BrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCESS.EXCESSBYAGE", 1.25);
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

double BrokerExcessRater::rateSurchargeForPeril(const BrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCESS.SURCHARGEFORPERIL", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExcessRater::rateLevyByClass(const BrokerExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXCESS.LEVYBYCLASS", 0.95);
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

}  // namespace qnm::pricing
