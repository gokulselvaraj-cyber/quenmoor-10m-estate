// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_carrier_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitCarrierRater::ApacTransitCarrierRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit carrier");
    }
}

double ApacTransitCarrierRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitCarrierRater::baseRate(const ApacTransitCarrierInput& in) const {
    const double rate = lookup("APAC_TRANSIT_CARRIER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacTransitCarrierRater::validate(const ApacTransitCarrierInput& in) const {
    std::vector<std::string> problems;
    if (in.carrier_no.empty()) problems.emplace_back("carrier no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double ApacTransitCarrierRater::rateBrokerageByAge(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.BROKERAGEBYAGE", 1.25);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCarrierRater::rateReserveByRoute(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.RESERVEBYROUTE", 1.25);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCarrierRater::rateDiscountForTerm(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.DISCOUNTFORTERM", 1.10);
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

double ApacTransitCarrierRater::rateSurcharge(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.SURCHARGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCarrierRater::rateSurchargeByClass(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.SURCHARGEBYCLASS", 1.25);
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

double ApacTransitCarrierRater::rateLevyByRoute(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.LEVYBYROUTE", 1.25);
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

double ApacTransitCarrierRater::rateExcessByRoute(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.EXCESSBYROUTE", 0.95);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCarrierRater::rateCommissionByAge(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.COMMISSIONBYAGE", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCarrierRater::rateReserveByAge(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.RESERVEBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCarrierRater::rateExcessByClass(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.EXCESSBYCLASS", 0.85);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCarrierRater::rateBrokerageByClass(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.BROKERAGEBYCLASS", 1.10);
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

double ApacTransitCarrierRater::rateLoading(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.LOADING", 1.25);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCarrierRater::rateLoadingByClass(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.LOADINGBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCarrierRater::rateBrokerage(const ApacTransitCarrierInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CARRIER.BROKERAGE", 0.95);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
