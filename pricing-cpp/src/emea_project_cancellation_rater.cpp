// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_project_cancellation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaProjectCancellationRater::EmeaProjectCancellationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea project cancellation");
    }
}

double EmeaProjectCancellationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaProjectCancellationRater::baseRate(const EmeaProjectCancellationInput& in) const {
    const double rate = lookup("EMEA_PROJECT_CANCELLATION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> EmeaProjectCancellationRater::validate(const EmeaProjectCancellationInput& in) const {
    std::vector<std::string> problems;
    if (in.cancellation_no.empty()) problems.emplace_back("cancellation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double EmeaProjectCancellationRater::rateBrokerageForPeril(const EmeaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CANCELLATION.BROKERAGEFORPERIL", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCancellationRater::rateReserveByAge(const EmeaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CANCELLATION.RESERVEBYAGE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCancellationRater::rateCommissionByClass(const EmeaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CANCELLATION.COMMISSIONBYCLASS", 0.85);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCancellationRater::rateBrokerageByClass(const EmeaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CANCELLATION.BROKERAGEBYCLASS", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCancellationRater::rateSurchargeForTerm(const EmeaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CANCELLATION.SURCHARGEFORTERM", 1.00);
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

double EmeaProjectCancellationRater::rateSurchargeByAge(const EmeaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CANCELLATION.SURCHARGEBYAGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCancellationRater::rateCommissionForTerm(const EmeaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CANCELLATION.COMMISSIONFORTERM", 0.85);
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

double EmeaProjectCancellationRater::rateDiscount(const EmeaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CANCELLATION.DISCOUNT", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCancellationRater::rateBrokerageByAge(const EmeaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CANCELLATION.BROKERAGEBYAGE", 0.85);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaProjectCancellationRater::rateCommissionByAge(const EmeaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CANCELLATION.COMMISSIONBYAGE", 0.95);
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

double EmeaProjectCancellationRater::rateLoadingForPeril(const EmeaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CANCELLATION.LOADINGFORPERIL", 0.95);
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

double EmeaProjectCancellationRater::rateLevyForTerm(const EmeaProjectCancellationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_PROJECT_CANCELLATION.LEVYFORTERM", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
