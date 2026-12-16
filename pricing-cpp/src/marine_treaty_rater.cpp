// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_treaty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineTreatyRater::MarineTreatyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine treaty");
    }
}

double MarineTreatyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineTreatyRater::baseRate(const MarineTreatyInput& in) const {
    const double rate = lookup("MARINE_TREATY.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> MarineTreatyRater::validate(const MarineTreatyInput& in) const {
    std::vector<std::string> problems;
    if (in.treaty_no.empty()) problems.emplace_back("treaty no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    return problems;
}

double MarineTreatyRater::rateLevyByRoute(const MarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_TREATY.LEVYBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineTreatyRater::rateSurcharge(const MarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_TREATY.SURCHARGE", 1.10);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineTreatyRater::rateBrokerage(const MarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_TREATY.BROKERAGE", 0.95);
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

double MarineTreatyRater::rateReserveByClass(const MarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_TREATY.RESERVEBYCLASS", 0.85);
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

double MarineTreatyRater::rateSurchargeByAge(const MarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_TREATY.SURCHARGEBYAGE", 0.95);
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

double MarineTreatyRater::rateLoadingByAge(const MarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_TREATY.LOADINGBYAGE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineTreatyRater::rateLoadingByRoute(const MarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_TREATY.LOADINGBYROUTE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineTreatyRater::rateLoadingByClass(const MarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_TREATY.LOADINGBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineTreatyRater::rateBrokerageForTerm(const MarineTreatyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_TREATY.BROKERAGEFORTERM", 1.10);
    if (in.priority > 1000000) {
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
