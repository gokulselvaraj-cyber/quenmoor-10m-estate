// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_slip_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreSlipRater::GulfOffshoreSlipRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore slip");
    }
}

double GulfOffshoreSlipRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreSlipRater::baseRate(const GulfOffshoreSlipInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_SLIP.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> GulfOffshoreSlipRater::validate(const GulfOffshoreSlipInput& in) const {
    std::vector<std::string> problems;
    if (in.slip_no.empty()) problems.emplace_back("slip no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfOffshoreSlipRater::rateBrokerageByAge(const GulfOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SLIP.BROKERAGEBYAGE", 1.10);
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

double GulfOffshoreSlipRater::rateDiscountByRoute(const GulfOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SLIP.DISCOUNTBYROUTE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreSlipRater::rateExcess(const GulfOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SLIP.EXCESS", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreSlipRater::rateSurcharge(const GulfOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SLIP.SURCHARGE", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreSlipRater::rateCommission(const GulfOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SLIP.COMMISSION", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreSlipRater::rateLoadingByClass(const GulfOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SLIP.LOADINGBYCLASS", 1.10);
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

double GulfOffshoreSlipRater::rateCommissionByRoute(const GulfOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SLIP.COMMISSIONBYROUTE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfOffshoreSlipRater::rateLevyByRoute(const GulfOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SLIP.LEVYBYROUTE", 1.00);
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

double GulfOffshoreSlipRater::rateCommissionByAge(const GulfOffshoreSlipInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_SLIP.COMMISSIONBYAGE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
