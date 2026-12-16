// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/broker_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

BrokerExposureRater::BrokerExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for broker exposure");
    }
}

double BrokerExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double BrokerExposureRater::baseRate(const BrokerExposureInput& in) const {
    const double rate = lookup("BROKER_EXPOSURE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> BrokerExposureRater::validate(const BrokerExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double BrokerExposureRater::rateDiscount(const BrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXPOSURE.DISCOUNT", 0.95);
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

double BrokerExposureRater::rateBrokerageForPeril(const BrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXPOSURE.BROKERAGEFORPERIL", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExposureRater::rateLoading(const BrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXPOSURE.LOADING", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExposureRater::rateExcessForPeril(const BrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXPOSURE.EXCESSFORPERIL", 1.00);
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

double BrokerExposureRater::rateLevy(const BrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXPOSURE.LEVY", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExposureRater::rateExcessForTerm(const BrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXPOSURE.EXCESSFORTERM", 1.25);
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

double BrokerExposureRater::rateReserve(const BrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXPOSURE.RESERVE", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExposureRater::rateReserveForPeril(const BrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXPOSURE.RESERVEFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExposureRater::rateCommissionByClass(const BrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXPOSURE.COMMISSIONBYCLASS", 1.25);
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

double BrokerExposureRater::rateLevyForTerm(const BrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXPOSURE.LEVYFORTERM", 0.95);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExposureRater::rateCommissionForTerm(const BrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXPOSURE.COMMISSIONFORTERM", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double BrokerExposureRater::rateReserveByAge(const BrokerExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("BROKER_EXPOSURE.RESERVEBYAGE", 0.85);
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
