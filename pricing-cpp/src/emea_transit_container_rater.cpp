// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitContainerRater::EmeaTransitContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit container");
    }
}

double EmeaTransitContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitContainerRater::baseRate(const EmeaTransitContainerInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_CONTAINER.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaTransitContainerRater::validate(const EmeaTransitContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaTransitContainerRater::rateCommissionByClass(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.COMMISSIONBYCLASS", 0.85);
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

double EmeaTransitContainerRater::rateLoadingByClass(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.LOADINGBYCLASS", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitContainerRater::rateCommissionForTerm(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.COMMISSIONFORTERM", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitContainerRater::rateLevyForTerm(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.LEVYFORTERM", 0.95);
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

double EmeaTransitContainerRater::rateSurchargeForPeril(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.SURCHARGEFORPERIL", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitContainerRater::rateExcessByRoute(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.EXCESSBYROUTE", 0.85);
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

double EmeaTransitContainerRater::rateLevyByAge(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.LEVYBYAGE", 0.85);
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

double EmeaTransitContainerRater::rateCommissionByRoute(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.COMMISSIONBYROUTE", 1.25);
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

double EmeaTransitContainerRater::rateLevy(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.LEVY", 0.85);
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

double EmeaTransitContainerRater::rateSurchargeForTerm(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.SURCHARGEFORTERM", 0.95);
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

double EmeaTransitContainerRater::rateBrokerageForTerm(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.BROKERAGEFORTERM", 1.25);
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

double EmeaTransitContainerRater::rateBrokerage(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.BROKERAGE", 1.10);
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

double EmeaTransitContainerRater::rateSurchargeByClass(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.SURCHARGEBYCLASS", 1.00);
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

double EmeaTransitContainerRater::rateReserveForTerm(const EmeaTransitContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CONTAINER.RESERVEFORTERM", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
