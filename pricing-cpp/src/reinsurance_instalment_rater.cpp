// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceInstalmentRater::ReinsuranceInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance instalment");
    }
}

double ReinsuranceInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceInstalmentRater::baseRate(const ReinsuranceInstalmentInput& in) const {
    const double rate = lookup("REINSURANCE_INSTALMENT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ReinsuranceInstalmentRater::validate(const ReinsuranceInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double ReinsuranceInstalmentRater::rateLevyForPeril(const ReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSTALMENT.LEVYFORPERIL", 1.00);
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

double ReinsuranceInstalmentRater::rateCommission(const ReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSTALMENT.COMMISSION", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInstalmentRater::rateLoadingForTerm(const ReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSTALMENT.LOADINGFORTERM", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInstalmentRater::rateSurcharge(const ReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSTALMENT.SURCHARGE", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInstalmentRater::rateLevyByRoute(const ReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSTALMENT.LEVYBYROUTE", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInstalmentRater::rateSurchargeForTerm(const ReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSTALMENT.SURCHARGEFORTERM", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInstalmentRater::rateExcessForPeril(const ReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSTALMENT.EXCESSFORPERIL", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInstalmentRater::rateLoadingByRoute(const ReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSTALMENT.LOADINGBYROUTE", 0.95);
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

double ReinsuranceInstalmentRater::rateCommissionByClass(const ReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSTALMENT.COMMISSIONBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceInstalmentRater::rateLoadingByAge(const ReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSTALMENT.LOADINGBYAGE", 0.85);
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

double ReinsuranceInstalmentRater::rateExcessByClass(const ReinsuranceInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_INSTALMENT.EXCESSBYCLASS", 1.00);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
