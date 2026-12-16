// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_project_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaProjectEndorsementRater::IberiaProjectEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia project endorsement");
    }
}

double IberiaProjectEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaProjectEndorsementRater::baseRate(const IberiaProjectEndorsementInput& in) const {
    const double rate = lookup("IBERIA_PROJECT_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> IberiaProjectEndorsementRater::validate(const IberiaProjectEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double IberiaProjectEndorsementRater::rateExcess(const IberiaProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ENDORSEMENT.EXCESS", 1.25);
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

double IberiaProjectEndorsementRater::rateLevyForPeril(const IberiaProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ENDORSEMENT.LEVYFORPERIL", 0.95);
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

double IberiaProjectEndorsementRater::rateSurchargeByAge(const IberiaProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ENDORSEMENT.SURCHARGEBYAGE", 0.85);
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

double IberiaProjectEndorsementRater::rateCommissionByRoute(const IberiaProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ENDORSEMENT.COMMISSIONBYROUTE", 1.00);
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

double IberiaProjectEndorsementRater::rateCommissionByClass(const IberiaProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ENDORSEMENT.COMMISSIONBYCLASS", 1.10);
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

double IberiaProjectEndorsementRater::rateDiscount(const IberiaProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ENDORSEMENT.DISCOUNT", 0.85);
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

double IberiaProjectEndorsementRater::rateSurchargeForPeril(const IberiaProjectEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_PROJECT_ENDORSEMENT.SURCHARGEFORPERIL", 1.00);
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

}  // namespace qnm::pricing
