// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreDepotRater::OffshoreDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore depot");
    }
}

double OffshoreDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreDepotRater::baseRate(const OffshoreDepotInput& in) const {
    const double rate = lookup("OFFSHORE_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> OffshoreDepotRater::validate(const OffshoreDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double OffshoreDepotRater::rateReserveForPeril(const OffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEPOT.RESERVEFORPERIL", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDepotRater::rateExcessByRoute(const OffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEPOT.EXCESSBYROUTE", 0.85);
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

double OffshoreDepotRater::rateExcessForPeril(const OffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEPOT.EXCESSFORPERIL", 1.10);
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

double OffshoreDepotRater::rateDiscountForTerm(const OffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEPOT.DISCOUNTFORTERM", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDepotRater::rateCommissionForTerm(const OffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEPOT.COMMISSIONFORTERM", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDepotRater::rateReserveByAge(const OffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEPOT.RESERVEBYAGE", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreDepotRater::rateBrokerageForTerm(const OffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEPOT.BROKERAGEFORTERM", 1.00);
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

double OffshoreDepotRater::rateLoadingByClass(const OffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEPOT.LOADINGBYCLASS", 1.25);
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

double OffshoreDepotRater::rateLoadingForPeril(const OffshoreDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_DEPOT.LOADINGFORPERIL", 1.10);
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

}  // namespace qnm::pricing
