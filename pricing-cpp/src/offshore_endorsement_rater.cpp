// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreEndorsementRater::OffshoreEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore endorsement");
    }
}

double OffshoreEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreEndorsementRater::baseRate(const OffshoreEndorsementInput& in) const {
    const double rate = lookup("OFFSHORE_ENDORSEMENT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> OffshoreEndorsementRater::validate(const OffshoreEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double OffshoreEndorsementRater::rateReserveByClass(const OffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ENDORSEMENT.RESERVEBYCLASS", 0.95);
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

double OffshoreEndorsementRater::rateLevyByAge(const OffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ENDORSEMENT.LEVYBYAGE", 1.00);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreEndorsementRater::rateReserveByAge(const OffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ENDORSEMENT.RESERVEBYAGE", 1.25);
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

double OffshoreEndorsementRater::rateExcessForPeril(const OffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ENDORSEMENT.EXCESSFORPERIL", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreEndorsementRater::rateLoadingForPeril(const OffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ENDORSEMENT.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreEndorsementRater::rateLevyForPeril(const OffshoreEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_ENDORSEMENT.LEVYFORPERIL", 0.95);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
