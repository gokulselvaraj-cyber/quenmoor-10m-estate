// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_broker_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfBrokerRenewalRater::GulfBrokerRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf broker renewal");
    }
}

double GulfBrokerRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfBrokerRenewalRater::baseRate(const GulfBrokerRenewalInput& in) const {
    const double rate = lookup("GULF_BROKER_RENEWAL.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> GulfBrokerRenewalRater::validate(const GulfBrokerRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfBrokerRenewalRater::rateSurchargeByClass(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.SURCHARGEBYCLASS", 1.25);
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

double GulfBrokerRenewalRater::rateReserveForPeril(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.RESERVEFORPERIL", 0.95);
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

double GulfBrokerRenewalRater::rateBrokerageByRoute(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.BROKERAGEBYROUTE", 0.95);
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

double GulfBrokerRenewalRater::rateDiscount(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.DISCOUNT", 1.00);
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

double GulfBrokerRenewalRater::rateDiscountForPeril(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.DISCOUNTFORPERIL", 0.85);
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

double GulfBrokerRenewalRater::rateCommissionByRoute(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.COMMISSIONBYROUTE", 1.10);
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

double GulfBrokerRenewalRater::rateLoadingForPeril(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.LOADINGFORPERIL", 0.95);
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

double GulfBrokerRenewalRater::rateCommissionForTerm(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.COMMISSIONFORTERM", 1.00);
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

double GulfBrokerRenewalRater::rateExcess(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.EXCESS", 1.10);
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

double GulfBrokerRenewalRater::rateBrokerageForPeril(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.BROKERAGEFORPERIL", 1.00);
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

double GulfBrokerRenewalRater::rateLoadingByClass(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.LOADINGBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfBrokerRenewalRater::rateExcessByRoute(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.EXCESSBYROUTE", 1.25);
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

double GulfBrokerRenewalRater::rateLevy(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.LEVY", 0.95);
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

double GulfBrokerRenewalRater::rateBrokerage(const GulfBrokerRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_BROKER_RENEWAL.BROKERAGE", 1.00);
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

}  // namespace qnm::pricing
