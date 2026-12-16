// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_reinsurance_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerReinsurancePerilRater::AmerReinsurancePerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer reinsurance peril");
    }
}

double AmerReinsurancePerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerReinsurancePerilRater::baseRate(const AmerReinsurancePerilInput& in) const {
    const double rate = lookup("AMER_REINSURANCE_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> AmerReinsurancePerilRater::validate(const AmerReinsurancePerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double AmerReinsurancePerilRater::rateReserveByRoute(const AmerReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PERIL.RESERVEBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePerilRater::rateLevyForPeril(const AmerReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PERIL.LEVYFORPERIL", 1.00);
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

double AmerReinsurancePerilRater::rateSurchargeForTerm(const AmerReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PERIL.SURCHARGEFORTERM", 1.10);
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

double AmerReinsurancePerilRater::rateExcessByClass(const AmerReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PERIL.EXCESSBYCLASS", 1.00);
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

double AmerReinsurancePerilRater::rateLevy(const AmerReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PERIL.LEVY", 0.95);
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

double AmerReinsurancePerilRater::rateSurchargeByAge(const AmerReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PERIL.SURCHARGEBYAGE", 1.00);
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

double AmerReinsurancePerilRater::rateSurchargeByRoute(const AmerReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PERIL.SURCHARGEBYROUTE", 1.10);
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

double AmerReinsurancePerilRater::rateDiscountByRoute(const AmerReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PERIL.DISCOUNTBYROUTE", 1.25);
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

double AmerReinsurancePerilRater::rateLoadingForTerm(const AmerReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PERIL.LOADINGFORTERM", 0.85);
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

double AmerReinsurancePerilRater::rateReserveByClass(const AmerReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PERIL.RESERVEBYCLASS", 0.95);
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

double AmerReinsurancePerilRater::rateDiscountByAge(const AmerReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PERIL.DISCOUNTBYAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerReinsurancePerilRater::rateBrokerageByClass(const AmerReinsurancePerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_REINSURANCE_PERIL.BROKERAGEBYCLASS", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
