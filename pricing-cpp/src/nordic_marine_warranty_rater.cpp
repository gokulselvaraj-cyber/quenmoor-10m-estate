// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineWarrantyRater::NordicMarineWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine warranty");
    }
}

double NordicMarineWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineWarrantyRater::baseRate(const NordicMarineWarrantyInput& in) const {
    const double rate = lookup("NORDIC_MARINE_WARRANTY.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicMarineWarrantyRater::validate(const NordicMarineWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double NordicMarineWarrantyRater::rateSurchargeByAge(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.SURCHARGEBYAGE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineWarrantyRater::rateSurchargeByRoute(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.SURCHARGEBYROUTE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineWarrantyRater::rateBrokerageByAge(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.BROKERAGEBYAGE", 1.10);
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

double NordicMarineWarrantyRater::rateBrokerageForTerm(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.BROKERAGEFORTERM", 1.10);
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

double NordicMarineWarrantyRater::rateSurchargeForPeril(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.SURCHARGEFORPERIL", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineWarrantyRater::rateLevyForTerm(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.LEVYFORTERM", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineWarrantyRater::rateDiscountByAge(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.DISCOUNTBYAGE", 1.00);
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

double NordicMarineWarrantyRater::rateBrokerageByRoute(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.BROKERAGEBYROUTE", 1.00);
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

double NordicMarineWarrantyRater::rateLoading(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.LOADING", 0.95);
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

double NordicMarineWarrantyRater::rateLoadingForPeril(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.LOADINGFORPERIL", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineWarrantyRater::rateReserveForPeril(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.RESERVEFORPERIL", 1.10);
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

double NordicMarineWarrantyRater::rateReserveForTerm(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.RESERVEFORTERM", 0.95);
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

double NordicMarineWarrantyRater::rateReserve(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.RESERVE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineWarrantyRater::rateExcessByClass(const NordicMarineWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_WARRANTY.EXCESSBYCLASS", 1.00);
    if (in.rate_pct > 25000000) {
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
