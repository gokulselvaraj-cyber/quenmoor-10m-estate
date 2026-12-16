// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_accumulation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreAccumulationRater::EmeaOffshoreAccumulationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore accumulation");
    }
}

double EmeaOffshoreAccumulationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreAccumulationRater::baseRate(const EmeaOffshoreAccumulationInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_ACCUMULATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaOffshoreAccumulationRater::validate(const EmeaOffshoreAccumulationInput& in) const {
    std::vector<std::string> problems;
    if (in.accumulation_no.empty()) problems.emplace_back("accumulation no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double EmeaOffshoreAccumulationRater::rateLevyByRoute(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.LEVYBYROUTE", 1.00);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAccumulationRater::rateLevyByClass(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.LEVYBYCLASS", 0.95);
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

double EmeaOffshoreAccumulationRater::rateExcessByRoute(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.EXCESSBYROUTE", 1.00);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAccumulationRater::rateLoading(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.LOADING", 1.10);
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

double EmeaOffshoreAccumulationRater::rateBrokerageByAge(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.BROKERAGEBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAccumulationRater::rateBrokerageForPeril(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.BROKERAGEFORPERIL", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAccumulationRater::rateSurchargeByAge(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.SURCHARGEBYAGE", 0.95);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAccumulationRater::rateExcessForPeril(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.EXCESSFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAccumulationRater::rateLevyForPeril(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.LEVYFORPERIL", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAccumulationRater::rateCommission(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.COMMISSION", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAccumulationRater::rateBrokerageByRoute(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.BROKERAGEBYROUTE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAccumulationRater::rateBrokerageByClass(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.BROKERAGEBYCLASS", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAccumulationRater::rateExcess(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.EXCESS", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreAccumulationRater::rateLevyByAge(const EmeaOffshoreAccumulationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_ACCUMULATION.LEVYBYAGE", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
