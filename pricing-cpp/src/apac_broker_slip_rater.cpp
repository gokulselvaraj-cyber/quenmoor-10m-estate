// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerSlipRater::ApacBrokerSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker slip");
    }
}

double ApacBrokerSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerSlipRater::baseRate(const ApacBrokerSlipInput& in) const {
    const double rate = lookup("APAC_BROKER_SLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacBrokerSlipRater::validate(const ApacBrokerSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double ApacBrokerSlipRater::rateDiscountByClass(const ApacBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SLIP.DISCOUNTBYCLASS", 0.95);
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

double ApacBrokerSlipRater::rateLevyForTerm(const ApacBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SLIP.LEVYFORTERM", 1.25);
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

double ApacBrokerSlipRater::rateDiscount(const ApacBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SLIP.DISCOUNT", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSlipRater::rateLevy(const ApacBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SLIP.LEVY", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerSlipRater::rateCommission(const ApacBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SLIP.COMMISSION", 0.85);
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

double ApacBrokerSlipRater::rateBrokerageForTerm(const ApacBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SLIP.BROKERAGEFORTERM", 1.00);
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

double ApacBrokerSlipRater::rateCommissionForPeril(const ApacBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SLIP.COMMISSIONFORPERIL", 1.00);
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

double ApacBrokerSlipRater::rateBrokerageByRoute(const ApacBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SLIP.BROKERAGEBYROUTE", 1.10);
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

double ApacBrokerSlipRater::rateDiscountByRoute(const ApacBrokerSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_SLIP.DISCOUNTBYROUTE", 0.85);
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

}  // namespace qnm::pricing
