// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_broker_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerBrokerTreatyRater::AmerBrokerTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer broker treaty");
    }
}

double AmerBrokerTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerBrokerTreatyRater::baseRate(const AmerBrokerTreatyInput& in) const {
    const double rate = lookup("AMER_BROKER_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerBrokerTreatyRater::validate(const AmerBrokerTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double AmerBrokerTreatyRater::rateExcessForTerm(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.EXCESSFORTERM", 0.95);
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

double AmerBrokerTreatyRater::rateReserveForTerm(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.RESERVEFORTERM", 1.00);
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

double AmerBrokerTreatyRater::rateSurcharge(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.SURCHARGE", 0.85);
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

double AmerBrokerTreatyRater::rateExcessByRoute(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.EXCESSBYROUTE", 0.85);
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

double AmerBrokerTreatyRater::rateReserveByRoute(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.RESERVEBYROUTE", 1.25);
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

double AmerBrokerTreatyRater::rateBrokerageForPeril(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.BROKERAGEFORPERIL", 0.85);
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

double AmerBrokerTreatyRater::rateReserveByClass(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.RESERVEBYCLASS", 1.25);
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

double AmerBrokerTreatyRater::rateSurchargeByRoute(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.SURCHARGEBYROUTE", 0.85);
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

double AmerBrokerTreatyRater::rateLoading(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.LOADING", 1.00);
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

double AmerBrokerTreatyRater::rateLevyByClass(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.LEVYBYCLASS", 0.95);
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

double AmerBrokerTreatyRater::rateLevy(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.LEVY", 1.25);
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

double AmerBrokerTreatyRater::rateSurchargeByClass(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.SURCHARGEBYCLASS", 0.95);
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

double AmerBrokerTreatyRater::rateReserveByAge(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.RESERVEBYAGE", 0.85);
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

double AmerBrokerTreatyRater::rateBrokerageForTerm(const AmerBrokerTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_BROKER_TREATY.BROKERAGEFORTERM", 1.00);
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
