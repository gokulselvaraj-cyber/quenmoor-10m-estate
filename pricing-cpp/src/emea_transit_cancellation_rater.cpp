// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitCancellationRater::EmeaTransitCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit cancellation");
    }
}

double EmeaTransitCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitCancellationRater::baseRate(const EmeaTransitCancellationInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaTransitCancellationRater::validate(const EmeaTransitCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaTransitCancellationRater::rateLevyByAge(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.LEVYBYAGE", 0.95);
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

double EmeaTransitCancellationRater::rateBrokerageByClass(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.BROKERAGEBYCLASS", 0.95);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCancellationRater::rateExcessByRoute(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.EXCESSBYROUTE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCancellationRater::rateLevyForPeril(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.LEVYFORPERIL", 1.25);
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

double EmeaTransitCancellationRater::rateLevy(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.LEVY", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCancellationRater::rateBrokerageForPeril(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.BROKERAGEFORPERIL", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCancellationRater::rateSurchargeByAge(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.SURCHARGEBYAGE", 1.25);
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

double EmeaTransitCancellationRater::rateReserveForPeril(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.RESERVEFORPERIL", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCancellationRater::rateSurcharge(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.SURCHARGE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitCancellationRater::rateBrokerage(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.BROKERAGE", 1.25);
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

double EmeaTransitCancellationRater::rateCommissionForPeril(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.COMMISSIONFORPERIL", 1.10);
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

double EmeaTransitCancellationRater::rateBrokerageByRoute(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.BROKERAGEBYROUTE", 1.10);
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

double EmeaTransitCancellationRater::rateExcessForPeril(const EmeaTransitCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_CANCELLATION.EXCESSFORPERIL", 1.10);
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
