// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_transit_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacTransitCessionRater::ApacTransitCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac transit cession");
    }
}

double ApacTransitCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacTransitCessionRater::baseRate(const ApacTransitCessionInput& in) const {
    const double rate = lookup("APAC_TRANSIT_CESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacTransitCessionRater::validate(const ApacTransitCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacTransitCessionRater::rateCommissionForTerm(const ApacTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CESSION.COMMISSIONFORTERM", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCessionRater::rateLoadingForPeril(const ApacTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CESSION.LOADINGFORPERIL", 1.10);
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

double ApacTransitCessionRater::rateBrokerageByAge(const ApacTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CESSION.BROKERAGEBYAGE", 1.25);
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

double ApacTransitCessionRater::rateReserveForTerm(const ApacTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CESSION.RESERVEFORTERM", 1.00);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCessionRater::rateLoading(const ApacTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CESSION.LOADING", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCessionRater::rateDiscountForPeril(const ApacTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CESSION.DISCOUNTFORPERIL", 1.00);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCessionRater::rateSurchargeForPeril(const ApacTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CESSION.SURCHARGEFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacTransitCessionRater::rateLoadingByAge(const ApacTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CESSION.LOADINGBYAGE", 1.00);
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

double ApacTransitCessionRater::rateBrokerageByClass(const ApacTransitCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_TRANSIT_CESSION.BROKERAGEBYCLASS", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
