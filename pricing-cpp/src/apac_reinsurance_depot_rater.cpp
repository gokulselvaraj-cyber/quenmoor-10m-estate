// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceDepotRater::ApacReinsuranceDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance depot");
    }
}

double ApacReinsuranceDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceDepotRater::baseRate(const ApacReinsuranceDepotInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_DEPOT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacReinsuranceDepotRater::validate(const ApacReinsuranceDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    return problems;
}

double ApacReinsuranceDepotRater::rateBrokerage(const ApacReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEPOT.BROKERAGE", 1.00);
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

double ApacReinsuranceDepotRater::rateLoadingForPeril(const ApacReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEPOT.LOADINGFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceDepotRater::rateDiscountForPeril(const ApacReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEPOT.DISCOUNTFORPERIL", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceDepotRater::rateSurchargeByClass(const ApacReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEPOT.SURCHARGEBYCLASS", 1.10);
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

double ApacReinsuranceDepotRater::rateCommissionByClass(const ApacReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEPOT.COMMISSIONBYCLASS", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceDepotRater::rateDiscountByAge(const ApacReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEPOT.DISCOUNTBYAGE", 0.95);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceDepotRater::rateSurchargeForTerm(const ApacReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEPOT.SURCHARGEFORTERM", 0.85);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceDepotRater::rateSurchargeByRoute(const ApacReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEPOT.SURCHARGEBYROUTE", 0.85);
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

double ApacReinsuranceDepotRater::rateLevy(const ApacReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEPOT.LEVY", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceDepotRater::rateCommissionByRoute(const ApacReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_DEPOT.COMMISSIONBYROUTE", 1.00);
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
