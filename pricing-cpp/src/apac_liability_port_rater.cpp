// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_port_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityPortRater::ApacLiabilityPortRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability port");
    }
}

double ApacLiabilityPortRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityPortRater::baseRate(const ApacLiabilityPortInput& in) const {
    const double rate = lookup("APAC_LIABILITY_PORT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacLiabilityPortRater::validate(const ApacLiabilityPortInput& in) const {
    std::vector<std::string> problems;
    if (in.port_no.empty()) problems.emplace_back("port no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacLiabilityPortRater::rateBrokerageByClass(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.BROKERAGEBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPortRater::rateSurcharge(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.SURCHARGE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPortRater::rateLoadingByAge(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.LOADINGBYAGE", 1.10);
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

double ApacLiabilityPortRater::rateReserveByRoute(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.RESERVEBYROUTE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPortRater::rateLoadingForTerm(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.LOADINGFORTERM", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPortRater::rateExcess(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.EXCESS", 0.95);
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

double ApacLiabilityPortRater::rateLevyByClass(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.LEVYBYCLASS", 0.95);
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

double ApacLiabilityPortRater::rateSurchargeForPeril(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.SURCHARGEFORPERIL", 1.10);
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

double ApacLiabilityPortRater::rateBrokerageByRoute(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.BROKERAGEBYROUTE", 0.95);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPortRater::rateReserveByAge(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.RESERVEBYAGE", 0.85);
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

double ApacLiabilityPortRater::rateLoading(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.LOADING", 1.00);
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

double ApacLiabilityPortRater::rateDiscount(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.DISCOUNT", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityPortRater::rateCommissionForPeril(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.COMMISSIONFORPERIL", 1.00);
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

double ApacLiabilityPortRater::rateBrokerageByAge(const ApacLiabilityPortInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_PORT.BROKERAGEBYAGE", 1.25);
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

}  // namespace qnm::pricing
