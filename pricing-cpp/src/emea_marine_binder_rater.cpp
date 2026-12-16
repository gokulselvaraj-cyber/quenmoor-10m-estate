// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_marine_binder_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaMarineBinderRater::EmeaMarineBinderRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea marine binder");
    }
}

double EmeaMarineBinderRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaMarineBinderRater::baseRate(const EmeaMarineBinderInput& in) const {
    const double rate = lookup("EMEA_MARINE_BINDER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaMarineBinderRater::validate(const EmeaMarineBinderInput& in) const {
    std::vector<std::string> problems;
    if (in.binder_no.empty()) problems.emplace_back("binder no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double EmeaMarineBinderRater::rateDiscountByAge(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.DISCOUNTBYAGE", 0.85);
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

double EmeaMarineBinderRater::rateDiscountForPeril(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.DISCOUNTFORPERIL", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBinderRater::rateCommissionByClass(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.COMMISSIONBYCLASS", 1.00);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBinderRater::rateExcessForTerm(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.EXCESSFORTERM", 0.85);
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

double EmeaMarineBinderRater::rateBrokerageForPeril(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.BROKERAGEFORPERIL", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBinderRater::rateCommissionForPeril(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.COMMISSIONFORPERIL", 0.85);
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

double EmeaMarineBinderRater::rateSurchargeByRoute(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.SURCHARGEBYROUTE", 1.25);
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

double EmeaMarineBinderRater::rateLevyForPeril(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.LEVYFORPERIL", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBinderRater::rateBrokerageForTerm(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.BROKERAGEFORTERM", 0.95);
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

double EmeaMarineBinderRater::rateReserveByClass(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.RESERVEBYCLASS", 0.85);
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

double EmeaMarineBinderRater::rateBrokerageByClass(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.BROKERAGEBYCLASS", 0.95);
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

double EmeaMarineBinderRater::rateReserveByRoute(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.RESERVEBYROUTE", 0.85);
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

double EmeaMarineBinderRater::rateLoadingByClass(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.LOADINGBYCLASS", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaMarineBinderRater::rateLevyForTerm(const EmeaMarineBinderInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_MARINE_BINDER.LEVYFORTERM", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
