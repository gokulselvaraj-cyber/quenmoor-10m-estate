// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreDepotRater::EmeaOffshoreDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore depot");
    }
}

double EmeaOffshoreDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreDepotRater::baseRate(const EmeaOffshoreDepotInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_DEPOT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaOffshoreDepotRater::validate(const EmeaOffshoreDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double EmeaOffshoreDepotRater::rateSurchargeByClass(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.SURCHARGEBYCLASS", 1.25);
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

double EmeaOffshoreDepotRater::rateLoadingByClass(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.LOADINGBYCLASS", 1.10);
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

double EmeaOffshoreDepotRater::rateLoadingForTerm(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.LOADINGFORTERM", 1.10);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreDepotRater::rateLevyByClass(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.LEVYBYCLASS", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreDepotRater::rateExcessByRoute(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.EXCESSBYROUTE", 0.95);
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

double EmeaOffshoreDepotRater::rateLoading(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.LOADING", 1.10);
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

double EmeaOffshoreDepotRater::rateLevyForPeril(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.LEVYFORPERIL", 1.10);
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

double EmeaOffshoreDepotRater::rateBrokerageByClass(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.BROKERAGEBYCLASS", 0.85);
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

double EmeaOffshoreDepotRater::rateLoadingForPeril(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.LOADINGFORPERIL", 1.00);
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

double EmeaOffshoreDepotRater::rateExcessByAge(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.EXCESSBYAGE", 1.00);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreDepotRater::rateSurchargeByAge(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.SURCHARGEBYAGE", 1.25);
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

double EmeaOffshoreDepotRater::rateLevy(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.LEVY", 1.00);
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

double EmeaOffshoreDepotRater::rateSurchargeForTerm(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.SURCHARGEFORTERM", 1.00);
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

double EmeaOffshoreDepotRater::rateReserveForPeril(const EmeaOffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_DEPOT.RESERVEFORPERIL", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
