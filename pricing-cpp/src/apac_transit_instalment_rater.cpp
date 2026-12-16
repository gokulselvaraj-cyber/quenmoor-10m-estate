// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitInstalmentRater::ApacTransitInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit instalment");
    }
}

double ApacTransitInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitInstalmentRater::baseRate(const ApacTransitInstalmentInput& in) const {
    const double rate = lookup("APAC_TRANSIT_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacTransitInstalmentRater::validate(const ApacTransitInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacTransitInstalmentRater::rateCommissionByAge(const ApacTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSTALMENT.COMMISSIONBYAGE", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitInstalmentRater::rateLoadingByAge(const ApacTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSTALMENT.LOADINGBYAGE", 1.10);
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

double ApacTransitInstalmentRater::rateBrokerageByClass(const ApacTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSTALMENT.BROKERAGEBYCLASS", 1.00);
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

double ApacTransitInstalmentRater::rateSurchargeByRoute(const ApacTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSTALMENT.SURCHARGEBYROUTE", 1.00);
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

double ApacTransitInstalmentRater::rateSurcharge(const ApacTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSTALMENT.SURCHARGE", 0.85);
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

double ApacTransitInstalmentRater::rateCommission(const ApacTransitInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_INSTALMENT.COMMISSION", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
