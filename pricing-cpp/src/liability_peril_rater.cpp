// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityPerilRater::LiabilityPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability peril");
    }
}

double LiabilityPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityPerilRater::baseRate(const LiabilityPerilInput& in) const {
    const double rate = lookup("LIABILITY_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> LiabilityPerilRater::validate(const LiabilityPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double LiabilityPerilRater::rateSurchargeForTerm(const LiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PERIL.SURCHARGEFORTERM", 0.95);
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

double LiabilityPerilRater::rateBrokerageForPeril(const LiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PERIL.BROKERAGEFORPERIL", 1.25);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPerilRater::rateLoadingByAge(const LiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PERIL.LOADINGBYAGE", 1.00);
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

double LiabilityPerilRater::rateCommissionForTerm(const LiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PERIL.COMMISSIONFORTERM", 1.10);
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

double LiabilityPerilRater::rateExcessByAge(const LiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PERIL.EXCESSBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPerilRater::rateCommissionByAge(const LiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PERIL.COMMISSIONBYAGE", 1.00);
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

double LiabilityPerilRater::rateLoadingForPeril(const LiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PERIL.LOADINGFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPerilRater::rateReserveByClass(const LiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PERIL.RESERVEBYCLASS", 0.85);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityPerilRater::rateExcessByClass(const LiabilityPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_PERIL.EXCESSBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
