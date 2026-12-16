// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_hull_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacHullCarrierRater::ApacHullCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac hull carrier");
    }
}

double ApacHullCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacHullCarrierRater::baseRate(const ApacHullCarrierInput& in) const {
    const double rate = lookup("APAC_HULL_CARRIER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacHullCarrierRater::validate(const ApacHullCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacHullCarrierRater::rateDiscount(const ApacHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CARRIER.DISCOUNT", 1.10);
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

double ApacHullCarrierRater::rateExcessByClass(const ApacHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CARRIER.EXCESSBYCLASS", 1.10);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCarrierRater::rateExcessForPeril(const ApacHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CARRIER.EXCESSFORPERIL", 1.00);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCarrierRater::rateSurchargeByClass(const ApacHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CARRIER.SURCHARGEBYCLASS", 0.85);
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

double ApacHullCarrierRater::rateBrokerageForPeril(const ApacHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CARRIER.BROKERAGEFORPERIL", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCarrierRater::rateLoadingForPeril(const ApacHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CARRIER.LOADINGFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCarrierRater::rateLevyByClass(const ApacHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CARRIER.LEVYBYCLASS", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCarrierRater::rateDiscountForTerm(const ApacHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CARRIER.DISCOUNTFORTERM", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacHullCarrierRater::rateDiscountByRoute(const ApacHullCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_HULL_CARRIER.DISCOUNTBYROUTE", 1.00);
    if (in.priority > 1000) {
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
