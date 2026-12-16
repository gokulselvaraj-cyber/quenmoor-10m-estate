// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectPerilRater::ApacProjectPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project peril");
    }
}

double ApacProjectPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectPerilRater::baseRate(const ApacProjectPerilInput& in) const {
    const double rate = lookup("APAC_PROJECT_PERIL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacProjectPerilRater::validate(const ApacProjectPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacProjectPerilRater::rateLevyByAge(const ApacProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PERIL.LEVYBYAGE", 1.10);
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

double ApacProjectPerilRater::rateBrokerageByRoute(const ApacProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PERIL.BROKERAGEBYROUTE", 1.25);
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

double ApacProjectPerilRater::rateExcessForTerm(const ApacProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PERIL.EXCESSFORTERM", 1.25);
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

double ApacProjectPerilRater::rateDiscountByRoute(const ApacProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PERIL.DISCOUNTBYROUTE", 1.00);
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

double ApacProjectPerilRater::rateDiscountByClass(const ApacProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PERIL.DISCOUNTBYCLASS", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectPerilRater::rateLevyByClass(const ApacProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PERIL.LEVYBYCLASS", 1.10);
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

double ApacProjectPerilRater::rateSurchargeByAge(const ApacProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PERIL.SURCHARGEBYAGE", 1.00);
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

double ApacProjectPerilRater::rateSurchargeForTerm(const ApacProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PERIL.SURCHARGEFORTERM", 0.95);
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

double ApacProjectPerilRater::rateLoadingByRoute(const ApacProjectPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_PERIL.LOADINGBYROUTE", 1.10);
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

}  // namespace qnm::pricing
