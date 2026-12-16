// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreTreatyRater::ApacOffshoreTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore treaty");
    }
}

double ApacOffshoreTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreTreatyRater::baseRate(const ApacOffshoreTreatyInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_TREATY.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacOffshoreTreatyRater::validate(const ApacOffshoreTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacOffshoreTreatyRater::rateReserve(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.RESERVE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreTreatyRater::rateLevy(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.LEVY", 0.95);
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

double ApacOffshoreTreatyRater::rateExcessByClass(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.EXCESSBYCLASS", 1.10);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreTreatyRater::rateExcess(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.EXCESS", 1.00);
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

double ApacOffshoreTreatyRater::rateExcessByAge(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.EXCESSBYAGE", 1.10);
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

double ApacOffshoreTreatyRater::rateCommissionForPeril(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.COMMISSIONFORPERIL", 0.95);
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

double ApacOffshoreTreatyRater::rateCommissionByAge(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.COMMISSIONBYAGE", 0.85);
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

double ApacOffshoreTreatyRater::rateReserveForTerm(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.RESERVEFORTERM", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreTreatyRater::rateExcessForTerm(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.EXCESSFORTERM", 0.85);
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

double ApacOffshoreTreatyRater::rateDiscount(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.DISCOUNT", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreTreatyRater::rateLevyByAge(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.LEVYBYAGE", 1.10);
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

double ApacOffshoreTreatyRater::rateLoadingByClass(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.LOADINGBYCLASS", 0.95);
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

double ApacOffshoreTreatyRater::rateExcessByRoute(const ApacOffshoreTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_TREATY.EXCESSBYROUTE", 0.85);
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

}  // namespace qnm::pricing
