// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_transit_deductible_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaTransitDeductibleRater::EmeaTransitDeductibleRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea transit deductible");
    }
}

double EmeaTransitDeductibleRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaTransitDeductibleRater::baseRate(const EmeaTransitDeductibleInput& in) const {
    const double rate = lookup("EMEA_TRANSIT_DEDUCTIBLE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> EmeaTransitDeductibleRater::validate(const EmeaTransitDeductibleInput& in) const {
    std::vector<std::string> problems;
    if (in.deductible_no.empty()) problems.emplace_back("deductible no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double EmeaTransitDeductibleRater::rateExcessByRoute(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.EXCESSBYROUTE", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitDeductibleRater::rateExcessByClass(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.EXCESSBYCLASS", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitDeductibleRater::rateLevyByRoute(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.LEVYBYROUTE", 1.25);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitDeductibleRater::rateCommissionByClass(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.COMMISSIONBYCLASS", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitDeductibleRater::rateBrokerageByAge(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.BROKERAGEBYAGE", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitDeductibleRater::rateBrokerageForTerm(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.BROKERAGEFORTERM", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitDeductibleRater::rateExcessForPeril(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.EXCESSFORPERIL", 1.10);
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

double EmeaTransitDeductibleRater::rateLoadingByClass(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.LOADINGBYCLASS", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitDeductibleRater::rateReserve(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.RESERVE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitDeductibleRater::rateLevyByClass(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.LEVYBYCLASS", 1.25);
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

double EmeaTransitDeductibleRater::rateLoadingByAge(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.LOADINGBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaTransitDeductibleRater::rateCommissionForTerm(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.COMMISSIONFORTERM", 1.10);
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

double EmeaTransitDeductibleRater::rateSurchargeForTerm(const EmeaTransitDeductibleInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_TRANSIT_DEDUCTIBLE.SURCHARGEFORTERM", 0.85);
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

}  // namespace qnm::pricing
