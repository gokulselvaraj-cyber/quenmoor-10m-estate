// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerCommissionRater::NordicBrokerCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker commission");
    }
}

double NordicBrokerCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerCommissionRater::baseRate(const NordicBrokerCommissionInput& in) const {
    const double rate = lookup("NORDIC_BROKER_COMMISSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicBrokerCommissionRater::validate(const NordicBrokerCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double NordicBrokerCommissionRater::rateReserveForPeril(const NordicBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COMMISSION.RESERVEFORPERIL", 1.25);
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

double NordicBrokerCommissionRater::rateCommissionForPeril(const NordicBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COMMISSION.COMMISSIONFORPERIL", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCommissionRater::rateReserveByRoute(const NordicBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COMMISSION.RESERVEBYROUTE", 1.00);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCommissionRater::rateLoadingForPeril(const NordicBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COMMISSION.LOADINGFORPERIL", 0.95);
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

double NordicBrokerCommissionRater::rateCommissionByAge(const NordicBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COMMISSION.COMMISSIONBYAGE", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCommissionRater::rateBrokerageByClass(const NordicBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COMMISSION.BROKERAGEBYCLASS", 1.25);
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

double NordicBrokerCommissionRater::rateReserve(const NordicBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COMMISSION.RESERVE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCommissionRater::rateLevyByRoute(const NordicBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COMMISSION.LEVYBYROUTE", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCommissionRater::rateBrokerageForTerm(const NordicBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COMMISSION.BROKERAGEFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCommissionRater::rateLevyForPeril(const NordicBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COMMISSION.LEVYFORPERIL", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerCommissionRater::rateBrokerageForPeril(const NordicBrokerCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_COMMISSION.BROKERAGEFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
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
