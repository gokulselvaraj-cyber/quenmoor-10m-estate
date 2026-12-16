// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitTreatyRater::ApacTransitTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit treaty");
    }
}

double ApacTransitTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitTreatyRater::baseRate(const ApacTransitTreatyInput& in) const {
    const double rate = lookup("APAC_TRANSIT_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacTransitTreatyRater::validate(const ApacTransitTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacTransitTreatyRater::rateLoadingByRoute(const ApacTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TREATY.LOADINGBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitTreatyRater::rateLoadingForTerm(const ApacTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TREATY.LOADINGFORTERM", 0.95);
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

double ApacTransitTreatyRater::rateLevy(const ApacTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TREATY.LEVY", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitTreatyRater::rateExcessByAge(const ApacTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TREATY.EXCESSBYAGE", 0.85);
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

double ApacTransitTreatyRater::rateReserveByRoute(const ApacTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TREATY.RESERVEBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitTreatyRater::rateSurchargeForPeril(const ApacTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TREATY.SURCHARGEFORPERIL", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitTreatyRater::rateReserveByClass(const ApacTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TREATY.RESERVEBYCLASS", 0.95);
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

double ApacTransitTreatyRater::rateReserve(const ApacTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TREATY.RESERVE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitTreatyRater::rateSurchargeByAge(const ApacTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TREATY.SURCHARGEBYAGE", 0.95);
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

double ApacTransitTreatyRater::rateCommissionForTerm(const ApacTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TREATY.COMMISSIONFORTERM", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitTreatyRater::rateSurchargeByClass(const ApacTransitTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_TREATY.SURCHARGEBYCLASS", 1.00);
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

}  // namespace qnm::pricing
