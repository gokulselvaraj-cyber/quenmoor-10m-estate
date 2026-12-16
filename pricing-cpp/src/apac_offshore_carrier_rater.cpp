// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreCarrierRater::ApacOffshoreCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore carrier");
    }
}

double ApacOffshoreCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreCarrierRater::baseRate(const ApacOffshoreCarrierInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_CARRIER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacOffshoreCarrierRater::validate(const ApacOffshoreCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    return problems;
}

double ApacOffshoreCarrierRater::rateCommissionByRoute(const ApacOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CARRIER.COMMISSIONBYROUTE", 1.25);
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

double ApacOffshoreCarrierRater::rateCommissionByAge(const ApacOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CARRIER.COMMISSIONBYAGE", 1.25);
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

double ApacOffshoreCarrierRater::rateDiscountByAge(const ApacOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CARRIER.DISCOUNTBYAGE", 0.95);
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

double ApacOffshoreCarrierRater::rateSurchargeByAge(const ApacOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CARRIER.SURCHARGEBYAGE", 1.10);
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

double ApacOffshoreCarrierRater::rateExcessByRoute(const ApacOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CARRIER.EXCESSBYROUTE", 1.25);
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

double ApacOffshoreCarrierRater::rateLevyByRoute(const ApacOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CARRIER.LEVYBYROUTE", 0.95);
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

double ApacOffshoreCarrierRater::rateLevyByClass(const ApacOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CARRIER.LEVYBYCLASS", 1.25);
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

double ApacOffshoreCarrierRater::rateExcessByAge(const ApacOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CARRIER.EXCESSBYAGE", 1.25);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreCarrierRater::rateBrokerageByClass(const ApacOffshoreCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CARRIER.BROKERAGEBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
