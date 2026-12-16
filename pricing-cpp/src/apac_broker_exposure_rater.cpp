// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_broker_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacBrokerExposureRater::ApacBrokerExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac broker exposure");
    }
}

double ApacBrokerExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacBrokerExposureRater::baseRate(const ApacBrokerExposureInput& in) const {
    const double rate = lookup("APAC_BROKER_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacBrokerExposureRater::validate(const ApacBrokerExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacBrokerExposureRater::rateExcessByClass(const ApacBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXPOSURE.EXCESSBYCLASS", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerExposureRater::rateExcess(const ApacBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXPOSURE.EXCESS", 1.00);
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

double ApacBrokerExposureRater::rateExcessByRoute(const ApacBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXPOSURE.EXCESSBYROUTE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerExposureRater::rateLevy(const ApacBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXPOSURE.LEVY", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerExposureRater::rateReserveByRoute(const ApacBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXPOSURE.RESERVEBYROUTE", 1.25);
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

double ApacBrokerExposureRater::rateLevyForPeril(const ApacBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXPOSURE.LEVYFORPERIL", 1.25);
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

double ApacBrokerExposureRater::rateBrokerageByClass(const ApacBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXPOSURE.BROKERAGEBYCLASS", 1.00);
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

double ApacBrokerExposureRater::rateSurcharge(const ApacBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXPOSURE.SURCHARGE", 1.25);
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

double ApacBrokerExposureRater::rateDiscount(const ApacBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXPOSURE.DISCOUNT", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacBrokerExposureRater::rateBrokerageForPeril(const ApacBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_BROKER_EXPOSURE.BROKERAGEFORPERIL", 1.10);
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

}  // namespace qnm::pricing
