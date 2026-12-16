// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_broker_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaBrokerExposureRater::IberiaBrokerExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia broker exposure");
    }
}

double IberiaBrokerExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaBrokerExposureRater::baseRate(const IberiaBrokerExposureInput& in) const {
    const double rate = lookup("IBERIA_BROKER_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> IberiaBrokerExposureRater::validate(const IberiaBrokerExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double IberiaBrokerExposureRater::rateDiscountByRoute(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.DISCOUNTBYROUTE", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerExposureRater::rateSurchargeByClass(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.SURCHARGEBYCLASS", 1.00);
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

double IberiaBrokerExposureRater::rateExcessByRoute(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.EXCESSBYROUTE", 1.10);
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

double IberiaBrokerExposureRater::rateReserveForPeril(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.RESERVEFORPERIL", 0.95);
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

double IberiaBrokerExposureRater::rateCommissionByRoute(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.COMMISSIONBYROUTE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerExposureRater::rateExcessByClass(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.EXCESSBYCLASS", 1.10);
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

double IberiaBrokerExposureRater::rateCommissionForPeril(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.COMMISSIONFORPERIL", 1.00);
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

double IberiaBrokerExposureRater::rateExcessForPeril(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.EXCESSFORPERIL", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerExposureRater::rateBrokerageForTerm(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.BROKERAGEFORTERM", 0.95);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerExposureRater::rateExcessByAge(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.EXCESSBYAGE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaBrokerExposureRater::rateExcessForTerm(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.EXCESSFORTERM", 1.25);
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

double IberiaBrokerExposureRater::rateSurcharge(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.SURCHARGE", 1.10);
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

double IberiaBrokerExposureRater::rateExcess(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.EXCESS", 1.10);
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

double IberiaBrokerExposureRater::rateCommissionByAge(const IberiaBrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_BROKER_EXPOSURE.COMMISSIONBYAGE", 1.10);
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

}  // namespace qnm::pricing
