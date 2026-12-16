// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_renewal_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitRenewalRater::ApacTransitRenewalRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit renewal");
    }
}

double ApacTransitRenewalRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitRenewalRater::baseRate(const ApacTransitRenewalInput& in) const {
    const double rate = lookup("APAC_TRANSIT_RENEWAL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacTransitRenewalRater::validate(const ApacTransitRenewalInput& in) const {
    std::vector<std::string> problems;
    if (in.renewal_no.empty()) problems.emplace_back("renewal no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double ApacTransitRenewalRater::rateCommissionByClass(const ApacTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RENEWAL.COMMISSIONBYCLASS", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRenewalRater::rateLevyByRoute(const ApacTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RENEWAL.LEVYBYROUTE", 0.85);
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

double ApacTransitRenewalRater::rateLoadingByRoute(const ApacTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RENEWAL.LOADINGBYROUTE", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRenewalRater::rateReserveByAge(const ApacTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RENEWAL.RESERVEBYAGE", 1.00);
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

double ApacTransitRenewalRater::rateLevyForTerm(const ApacTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RENEWAL.LEVYFORTERM", 0.85);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRenewalRater::rateSurchargeByAge(const ApacTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RENEWAL.SURCHARGEBYAGE", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitRenewalRater::rateDiscount(const ApacTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RENEWAL.DISCOUNT", 1.00);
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

double ApacTransitRenewalRater::rateBrokerageForTerm(const ApacTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RENEWAL.BROKERAGEFORTERM", 1.00);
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

double ApacTransitRenewalRater::rateCommissionForPeril(const ApacTransitRenewalInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_RENEWAL.COMMISSIONFORPERIL", 1.10);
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
