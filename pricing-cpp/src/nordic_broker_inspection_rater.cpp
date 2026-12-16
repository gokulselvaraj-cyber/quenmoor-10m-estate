// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_broker_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicBrokerInspectionRater::NordicBrokerInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic broker inspection");
    }
}

double NordicBrokerInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicBrokerInspectionRater::baseRate(const NordicBrokerInspectionInput& in) const {
    const double rate = lookup("NORDIC_BROKER_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicBrokerInspectionRater::validate(const NordicBrokerInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicBrokerInspectionRater::rateLevyByClass(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.LEVYBYCLASS", 1.10);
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

double NordicBrokerInspectionRater::rateDiscountByRoute(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.DISCOUNTBYROUTE", 0.95);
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

double NordicBrokerInspectionRater::rateBrokerageForPeril(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.BROKERAGEFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInspectionRater::rateCommissionForPeril(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.COMMISSIONFORPERIL", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInspectionRater::rateCommission(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.COMMISSION", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInspectionRater::rateLevy(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.LEVY", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInspectionRater::rateReserveForTerm(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.RESERVEFORTERM", 0.95);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInspectionRater::rateExcessForTerm(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.EXCESSFORTERM", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInspectionRater::rateLoading(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.LOADING", 0.85);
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

double NordicBrokerInspectionRater::rateExcess(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.EXCESS", 1.25);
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

double NordicBrokerInspectionRater::rateSurchargeForPeril(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.SURCHARGEFORPERIL", 1.25);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicBrokerInspectionRater::rateCommissionByRoute(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.COMMISSIONBYROUTE", 1.25);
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

double NordicBrokerInspectionRater::rateReserveByRoute(const NordicBrokerInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_BROKER_INSPECTION.RESERVEBYROUTE", 1.10);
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

}  // namespace qnm::pricing
