// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_reconciliation_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectReconciliationRater::ApacProjectReconciliationRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project reconciliation");
    }
}

double ApacProjectReconciliationRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectReconciliationRater::baseRate(const ApacProjectReconciliationInput& in) const {
    const double rate = lookup("APAC_PROJECT_RECONCILIATION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacProjectReconciliationRater::validate(const ApacProjectReconciliationInput& in) const {
    std::vector<std::string> problems;
    if (in.reconciliation_no.empty()) problems.emplace_back("reconciliation no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacProjectReconciliationRater::rateDiscountByClass(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.DISCOUNTBYCLASS", 1.10);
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

double ApacProjectReconciliationRater::rateDiscountByRoute(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.DISCOUNTBYROUTE", 1.10);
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

double ApacProjectReconciliationRater::rateCommissionByAge(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.COMMISSIONBYAGE", 1.10);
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

double ApacProjectReconciliationRater::rateSurchargeForPeril(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.SURCHARGEFORPERIL", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReconciliationRater::rateReserveByClass(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.RESERVEBYCLASS", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReconciliationRater::rateLoadingForTerm(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.LOADINGFORTERM", 1.00);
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

double ApacProjectReconciliationRater::rateSurchargeByClass(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.SURCHARGEBYCLASS", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReconciliationRater::rateReserveForTerm(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.RESERVEFORTERM", 0.95);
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

double ApacProjectReconciliationRater::rateCommissionByClass(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.COMMISSIONBYCLASS", 1.10);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReconciliationRater::rateSurchargeForTerm(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.SURCHARGEFORTERM", 1.00);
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

double ApacProjectReconciliationRater::rateDiscountForPeril(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.DISCOUNTFORPERIL", 1.00);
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

double ApacProjectReconciliationRater::rateDiscountForTerm(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.DISCOUNTFORTERM", 1.25);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReconciliationRater::rateBrokerageByAge(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.BROKERAGEBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectReconciliationRater::rateExcess(const ApacProjectReconciliationInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_RECONCILIATION.EXCESS", 1.00);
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

}  // namespace qnm::pricing
