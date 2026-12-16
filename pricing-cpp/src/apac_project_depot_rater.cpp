// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectDepotRater::ApacProjectDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project depot");
    }
}

double ApacProjectDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectDepotRater::baseRate(const ApacProjectDepotInput& in) const {
    const double rate = lookup("APAC_PROJECT_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacProjectDepotRater::validate(const ApacProjectDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacProjectDepotRater::rateDiscountByAge(const ApacProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEPOT.DISCOUNTBYAGE", 0.95);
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

double ApacProjectDepotRater::rateLevyByClass(const ApacProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEPOT.LEVYBYCLASS", 1.10);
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

double ApacProjectDepotRater::rateBrokerage(const ApacProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEPOT.BROKERAGE", 1.10);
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

double ApacProjectDepotRater::rateCommissionByRoute(const ApacProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEPOT.COMMISSIONBYROUTE", 1.10);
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

double ApacProjectDepotRater::rateSurchargeForTerm(const ApacProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEPOT.SURCHARGEFORTERM", 0.85);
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

double ApacProjectDepotRater::rateLoadingByAge(const ApacProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEPOT.LOADINGBYAGE", 0.95);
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

double ApacProjectDepotRater::rateLevyByRoute(const ApacProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEPOT.LEVYBYROUTE", 0.85);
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

double ApacProjectDepotRater::rateSurchargeByAge(const ApacProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEPOT.SURCHARGEBYAGE", 1.00);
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

double ApacProjectDepotRater::rateLoadingForTerm(const ApacProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEPOT.LOADINGFORTERM", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDepotRater::rateReserve(const ApacProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEPOT.RESERVE", 1.25);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectDepotRater::rateLevyForPeril(const ApacProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEPOT.LEVYFORPERIL", 0.85);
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

double ApacProjectDepotRater::rateLoadingByRoute(const ApacProjectDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_DEPOT.LOADINGBYROUTE", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
