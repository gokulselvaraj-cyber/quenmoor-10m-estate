// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_marine_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacMarineTreatyRater::ApacMarineTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac marine treaty");
    }
}

double ApacMarineTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacMarineTreatyRater::baseRate(const ApacMarineTreatyInput& in) const {
    const double rate = lookup("APAC_MARINE_TREATY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacMarineTreatyRater::validate(const ApacMarineTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacMarineTreatyRater::rateCommissionByRoute(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.COMMISSIONBYROUTE", 0.95);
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

double ApacMarineTreatyRater::rateReserve(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.RESERVE", 1.25);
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

double ApacMarineTreatyRater::rateReserveByRoute(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.RESERVEBYROUTE", 0.95);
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

double ApacMarineTreatyRater::rateSurchargeForPeril(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.SURCHARGEFORPERIL", 1.10);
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

double ApacMarineTreatyRater::rateLoadingByAge(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.LOADINGBYAGE", 0.95);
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

double ApacMarineTreatyRater::rateExcessByRoute(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.EXCESSBYROUTE", 0.85);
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

double ApacMarineTreatyRater::rateLevyForPeril(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.LEVYFORPERIL", 0.85);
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

double ApacMarineTreatyRater::rateLoadingForPeril(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.LOADINGFORPERIL", 1.00);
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

double ApacMarineTreatyRater::rateExcessByClass(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.EXCESSBYCLASS", 0.85);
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

double ApacMarineTreatyRater::rateLoadingForTerm(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.LOADINGFORTERM", 1.00);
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

double ApacMarineTreatyRater::rateBrokerageForTerm(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.BROKERAGEFORTERM", 0.95);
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

double ApacMarineTreatyRater::rateExcessByAge(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.EXCESSBYAGE", 1.00);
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

double ApacMarineTreatyRater::rateLevyByAge(const ApacMarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_MARINE_TREATY.LEVYBYAGE", 0.95);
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

}  // namespace qnm::pricing
