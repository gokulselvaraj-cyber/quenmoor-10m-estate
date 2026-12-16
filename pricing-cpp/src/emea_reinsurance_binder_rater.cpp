// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceBinderRater::EmeaReinsuranceBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance binder");
    }
}

double EmeaReinsuranceBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceBinderRater::baseRate(const EmeaReinsuranceBinderInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_BINDER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaReinsuranceBinderRater::validate(const EmeaReinsuranceBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double EmeaReinsuranceBinderRater::rateSurchargeByAge(const EmeaReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BINDER.SURCHARGEBYAGE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceBinderRater::rateExcessByClass(const EmeaReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BINDER.EXCESSBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceBinderRater::rateBrokerageByAge(const EmeaReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BINDER.BROKERAGEBYAGE", 0.95);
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

double EmeaReinsuranceBinderRater::rateCommissionByClass(const EmeaReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BINDER.COMMISSIONBYCLASS", 1.10);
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

double EmeaReinsuranceBinderRater::rateExcessForPeril(const EmeaReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BINDER.EXCESSFORPERIL", 1.00);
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

double EmeaReinsuranceBinderRater::rateReserve(const EmeaReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BINDER.RESERVE", 0.95);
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

double EmeaReinsuranceBinderRater::rateLoading(const EmeaReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BINDER.LOADING", 0.85);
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

double EmeaReinsuranceBinderRater::rateDiscountForPeril(const EmeaReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BINDER.DISCOUNTFORPERIL", 0.85);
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

double EmeaReinsuranceBinderRater::rateBrokerageForTerm(const EmeaReinsuranceBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_BINDER.BROKERAGEFORTERM", 1.10);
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
