// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_liability_route_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacLiabilityRouteRater::ApacLiabilityRouteRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac liability route");
    }
}

double ApacLiabilityRouteRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacLiabilityRouteRater::baseRate(const ApacLiabilityRouteInput& in) const {
    const double rate = lookup("APAC_LIABILITY_ROUTE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacLiabilityRouteRater::validate(const ApacLiabilityRouteInput& in) const {
    std::vector<std::string> problems;
    if (in.route_no.empty()) problems.emplace_back("route no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double ApacLiabilityRouteRater::rateDiscount(const ApacLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ROUTE.DISCOUNT", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRouteRater::rateExcess(const ApacLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ROUTE.EXCESS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRouteRater::rateReserve(const ApacLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ROUTE.RESERVE", 1.25);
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

double ApacLiabilityRouteRater::rateReserveForTerm(const ApacLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ROUTE.RESERVEFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRouteRater::rateReserveByClass(const ApacLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ROUTE.RESERVEBYCLASS", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRouteRater::rateReserveByRoute(const ApacLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ROUTE.RESERVEBYROUTE", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRouteRater::rateBrokerageByAge(const ApacLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ROUTE.BROKERAGEBYAGE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRouteRater::rateLoading(const ApacLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ROUTE.LOADING", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRouteRater::rateExcessByClass(const ApacLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ROUTE.EXCESSBYCLASS", 0.85);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRouteRater::rateCommissionByRoute(const ApacLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ROUTE.COMMISSIONBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRouteRater::rateBrokerage(const ApacLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ROUTE.BROKERAGE", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacLiabilityRouteRater::rateSurcharge(const ApacLiabilityRouteInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_LIABILITY_ROUTE.SURCHARGE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
