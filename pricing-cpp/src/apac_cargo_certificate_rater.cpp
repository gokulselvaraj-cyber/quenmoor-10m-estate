// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_cargo_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacCargoCertificateRater::ApacCargoCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac cargo certificate");
    }
}

double ApacCargoCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacCargoCertificateRater::baseRate(const ApacCargoCertificateInput& in) const {
    const double rate = lookup("APAC_CARGO_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacCargoCertificateRater::validate(const ApacCargoCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacCargoCertificateRater::rateLevy(const ApacCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CERTIFICATE.LEVY", 1.00);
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

double ApacCargoCertificateRater::rateReserveByClass(const ApacCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CERTIFICATE.RESERVEBYCLASS", 0.95);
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

double ApacCargoCertificateRater::rateBrokerageForTerm(const ApacCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CERTIFICATE.BROKERAGEFORTERM", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCertificateRater::rateLoadingForPeril(const ApacCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CERTIFICATE.LOADINGFORPERIL", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacCargoCertificateRater::rateCommissionByAge(const ApacCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_CARGO_CERTIFICATE.COMMISSIONBYAGE", 1.10);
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

}  // namespace qnm::pricing
