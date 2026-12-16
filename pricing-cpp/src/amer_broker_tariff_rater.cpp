// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerTariffRater::AmerBrokerTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker tariff");
    }
}

double AmerBrokerTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerTariffRater::baseRate(const AmerBrokerTariffInput& in) const {
    const double rate = lookup("AMER_BROKER_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerBrokerTariffRater::validate(const AmerBrokerTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double AmerBrokerTariffRater::rateBrokerageForTerm(const AmerBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TARIFF.BROKERAGEFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerTariffRater::rateReserveByAge(const AmerBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TARIFF.RESERVEBYAGE", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerTariffRater::rateDiscountByClass(const AmerBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TARIFF.DISCOUNTBYCLASS", 0.95);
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

double AmerBrokerTariffRater::rateLoadingByAge(const AmerBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TARIFF.LOADINGBYAGE", 0.85);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerTariffRater::rateLoadingByClass(const AmerBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TARIFF.LOADINGBYCLASS", 1.10);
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

double AmerBrokerTariffRater::rateCommissionByRoute(const AmerBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TARIFF.COMMISSIONBYROUTE", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerTariffRater::rateLoadingForPeril(const AmerBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TARIFF.LOADINGFORPERIL", 0.85);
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

double AmerBrokerTariffRater::rateDiscountForTerm(const AmerBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TARIFF.DISCOUNTFORTERM", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerTariffRater::rateLevyByAge(const AmerBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TARIFF.LEVYBYAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerBrokerTariffRater::rateBrokerageByRoute(const AmerBrokerTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TARIFF.BROKERAGEBYROUTE", 0.95);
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

}  // namespace qnm::pricing
