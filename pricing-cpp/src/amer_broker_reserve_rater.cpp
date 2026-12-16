// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerReserveRater::AmerBrokerReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker reserve");
    }
}

double AmerBrokerReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerReserveRater::baseRate(const AmerBrokerReserveInput& in) const {
    const double rate = lookup("AMER_BROKER_RESERVE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerBrokerReserveRater::validate(const AmerBrokerReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerBrokerReserveRater::rateDiscountForPeril(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.DISCOUNTFORPERIL", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReserveRater::rateLevyByRoute(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.LEVYBYROUTE", 0.95);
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

double AmerBrokerReserveRater::rateExcessForTerm(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.EXCESSFORTERM", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReserveRater::rateCommissionForTerm(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.COMMISSIONFORTERM", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReserveRater::rateReserve(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.RESERVE", 1.25);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReserveRater::rateReserveForTerm(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.RESERVEFORTERM", 0.85);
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

double AmerBrokerReserveRater::rateBrokerageForPeril(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.BROKERAGEFORPERIL", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReserveRater::rateSurchargeByAge(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.SURCHARGEBYAGE", 1.10);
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

double AmerBrokerReserveRater::rateSurchargeByClass(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.SURCHARGEBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReserveRater::rateSurchargeForTerm(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.SURCHARGEFORTERM", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReserveRater::rateBrokerageByRoute(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.BROKERAGEBYROUTE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReserveRater::rateExcess(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.EXCESS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerReserveRater::rateBrokerageForTerm(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.BROKERAGEFORTERM", 1.25);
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

double AmerBrokerReserveRater::rateLoadingForTerm(const AmerBrokerReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_RESERVE.LOADINGFORTERM", 1.10);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
