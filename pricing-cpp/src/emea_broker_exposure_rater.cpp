// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_broker_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaBrokerExposureRater::EmeaBrokerExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea broker exposure");
    }
}

double EmeaBrokerExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaBrokerExposureRater::baseRate(const EmeaBrokerExposureInput& in) const {
    const double rate = lookup("EMEA_BROKER_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> EmeaBrokerExposureRater::validate(const EmeaBrokerExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaBrokerExposureRater::rateCommissionForTerm(const EmeaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXPOSURE.COMMISSIONFORTERM", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerExposureRater::rateCommission(const EmeaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXPOSURE.COMMISSION", 0.85);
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

double EmeaBrokerExposureRater::rateBrokerageForTerm(const EmeaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXPOSURE.BROKERAGEFORTERM", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerExposureRater::rateBrokerageByRoute(const EmeaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXPOSURE.BROKERAGEBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerExposureRater::rateBrokerage(const EmeaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXPOSURE.BROKERAGE", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaBrokerExposureRater::rateLoadingForTerm(const EmeaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXPOSURE.LOADINGFORTERM", 0.85);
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

double EmeaBrokerExposureRater::rateDiscountForPeril(const EmeaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_BROKER_EXPOSURE.DISCOUNTFORPERIL", 0.85);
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

}  // namespace qnm::pricing
