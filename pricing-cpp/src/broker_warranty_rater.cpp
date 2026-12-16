// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerWarrantyRater::BrokerWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker warranty");
    }
}

double BrokerWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerWarrantyRater::baseRate(const BrokerWarrantyInput& in) const {
    const double rate = lookup("BROKER_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> BrokerWarrantyRater::validate(const BrokerWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    return problems;
}

double BrokerWarrantyRater::rateBrokerageByRoute(const BrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_WARRANTY.BROKERAGEBYROUTE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerWarrantyRater::rateReserveByAge(const BrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_WARRANTY.RESERVEBYAGE", 1.10);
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

double BrokerWarrantyRater::rateExcessByAge(const BrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_WARRANTY.EXCESSBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerWarrantyRater::rateSurchargeForPeril(const BrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_WARRANTY.SURCHARGEFORPERIL", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerWarrantyRater::rateReserve(const BrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_WARRANTY.RESERVE", 1.25);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerWarrantyRater::rateSurchargeByRoute(const BrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_WARRANTY.SURCHARGEBYROUTE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerWarrantyRater::rateCommissionByRoute(const BrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_WARRANTY.COMMISSIONBYROUTE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerWarrantyRater::rateExcessByRoute(const BrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_WARRANTY.EXCESSBYROUTE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerWarrantyRater::rateDiscountForPeril(const BrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_WARRANTY.DISCOUNTFORPERIL", 1.10);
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

double BrokerWarrantyRater::rateLevy(const BrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_WARRANTY.LEVY", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerWarrantyRater::rateCommissionForPeril(const BrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_WARRANTY.COMMISSIONFORPERIL", 0.95);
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

double BrokerWarrantyRater::rateCommissionForTerm(const BrokerWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_WARRANTY.COMMISSIONFORTERM", 1.10);
    if (in.sum_insured > 1000000) {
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
