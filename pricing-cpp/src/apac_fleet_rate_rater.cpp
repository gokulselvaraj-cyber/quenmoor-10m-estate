// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_rate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetRateRater::ApacFleetRateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet rate");
    }
}

double ApacFleetRateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetRateRater::baseRate(const ApacFleetRateInput& in) const {
    const double rate = lookup("APAC_FLEET_RATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacFleetRateRater::validate(const ApacFleetRateInput& in) const {
    std::vector<std::string> problems;
    if (in.rate_no.empty()) problems.emplace_back("rate no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacFleetRateRater::rateCommissionForTerm(const ApacFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RATE.COMMISSIONFORTERM", 1.10);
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

double ApacFleetRateRater::rateBrokerageByClass(const ApacFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RATE.BROKERAGEBYCLASS", 0.95);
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

double ApacFleetRateRater::rateLoadingByClass(const ApacFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RATE.LOADINGBYCLASS", 0.95);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetRateRater::rateLevyByRoute(const ApacFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RATE.LEVYBYROUTE", 1.10);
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

double ApacFleetRateRater::rateReserveByClass(const ApacFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RATE.RESERVEBYCLASS", 1.25);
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

double ApacFleetRateRater::rateExcessForPeril(const ApacFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RATE.EXCESSFORPERIL", 1.00);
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

double ApacFleetRateRater::rateExcessByClass(const ApacFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RATE.EXCESSBYCLASS", 1.25);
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

double ApacFleetRateRater::rateSurchargeForTerm(const ApacFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RATE.SURCHARGEFORTERM", 1.00);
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

double ApacFleetRateRater::rateExcessForTerm(const ApacFleetRateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_RATE.EXCESSFORTERM", 0.95);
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

}  // namespace qnm::pricing
