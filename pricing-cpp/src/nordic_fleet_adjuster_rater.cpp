// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_adjuster_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetAdjusterRater::NordicFleetAdjusterRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet adjuster");
    }
}

double NordicFleetAdjusterRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetAdjusterRater::baseRate(const NordicFleetAdjusterInput& in) const {
    const double rate = lookup("NORDIC_FLEET_ADJUSTER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicFleetAdjusterRater::validate(const NordicFleetAdjusterInput& in) const {
    std::vector<std::string> problems;
    if (in.adjuster_no.empty()) problems.emplace_back("adjuster no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double NordicFleetAdjusterRater::rateCommissionByAge(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.COMMISSIONBYAGE", 0.85);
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

double NordicFleetAdjusterRater::rateLoadingByAge(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.LOADINGBYAGE", 1.25);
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

double NordicFleetAdjusterRater::rateExcessByAge(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.EXCESSBYAGE", 1.10);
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

double NordicFleetAdjusterRater::rateCommissionForPeril(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.COMMISSIONFORPERIL", 0.95);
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

double NordicFleetAdjusterRater::rateBrokerageByAge(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.BROKERAGEBYAGE", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAdjusterRater::rateBrokerage(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.BROKERAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAdjusterRater::rateCommission(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.COMMISSION", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAdjusterRater::rateBrokerageByRoute(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.BROKERAGEBYROUTE", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAdjusterRater::rateDiscount(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.DISCOUNT", 1.00);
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

double NordicFleetAdjusterRater::rateExcessByClass(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.EXCESSBYCLASS", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAdjusterRater::rateLoadingByClass(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.LOADINGBYCLASS", 1.10);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetAdjusterRater::rateSurchargeByRoute(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.SURCHARGEBYROUTE", 1.10);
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

double NordicFleetAdjusterRater::rateExcess(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.EXCESS", 1.10);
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

double NordicFleetAdjusterRater::rateBrokerageByClass(const NordicFleetAdjusterInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_ADJUSTER.BROKERAGEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
