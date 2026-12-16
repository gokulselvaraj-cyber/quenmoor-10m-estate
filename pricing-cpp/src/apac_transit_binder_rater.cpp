// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitBinderRater::ApacTransitBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit binder");
    }
}

double ApacTransitBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitBinderRater::baseRate(const ApacTransitBinderInput& in) const {
    const double rate = lookup("APAC_TRANSIT_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacTransitBinderRater::validate(const ApacTransitBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacTransitBinderRater::rateCommissionByClass(const ApacTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BINDER.COMMISSIONBYCLASS", 1.25);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitBinderRater::rateLevyByRoute(const ApacTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BINDER.LEVYBYROUTE", 1.00);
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

double ApacTransitBinderRater::rateCommissionByAge(const ApacTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BINDER.COMMISSIONBYAGE", 1.10);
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

double ApacTransitBinderRater::rateExcess(const ApacTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BINDER.EXCESS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitBinderRater::rateLoadingForTerm(const ApacTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BINDER.LOADINGFORTERM", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitBinderRater::rateSurchargeForPeril(const ApacTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BINDER.SURCHARGEFORPERIL", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitBinderRater::rateReserveByRoute(const ApacTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BINDER.RESERVEBYROUTE", 0.85);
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

double ApacTransitBinderRater::rateSurchargeByAge(const ApacTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BINDER.SURCHARGEBYAGE", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitBinderRater::rateDiscount(const ApacTransitBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_BINDER.DISCOUNT", 0.95);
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

}  // namespace qnm::pricing
