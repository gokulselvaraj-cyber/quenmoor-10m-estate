// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerSlipRater::BrokerSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker slip");
    }
}

double BrokerSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerSlipRater::baseRate(const BrokerSlipInput& in) const {
    const double rate = lookup("BROKER_SLIP.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> BrokerSlipRater::validate(const BrokerSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double BrokerSlipRater::rateSurcharge(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.SURCHARGE", 1.00);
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

double BrokerSlipRater::rateBrokerageByAge(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.BROKERAGEBYAGE", 0.85);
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

double BrokerSlipRater::rateCommissionByClass(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.COMMISSIONBYCLASS", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSlipRater::rateDiscountByRoute(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.DISCOUNTBYROUTE", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSlipRater::rateBrokerageForTerm(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.BROKERAGEFORTERM", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSlipRater::rateLoadingForPeril(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.LOADINGFORPERIL", 0.95);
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

double BrokerSlipRater::rateLevyByRoute(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.LEVYBYROUTE", 1.25);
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

double BrokerSlipRater::rateLevyByClass(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.LEVYBYCLASS", 0.85);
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

double BrokerSlipRater::rateBrokerage(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.BROKERAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSlipRater::rateSurchargeByAge(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.SURCHARGEBYAGE", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerSlipRater::rateExcessByClass(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.EXCESSBYCLASS", 0.85);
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

double BrokerSlipRater::rateLoading(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.LOADING", 1.10);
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

double BrokerSlipRater::rateReserve(const BrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_SLIP.RESERVE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
