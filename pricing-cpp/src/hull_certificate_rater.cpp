// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/hull_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

HullCertificateRater::HullCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for hull certificate");
    }
}

double HullCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double HullCertificateRater::baseRate(const HullCertificateInput& in) const {
    const double rate = lookup("HULL_CERTIFICATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> HullCertificateRater::validate(const HullCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double HullCertificateRater::rateBrokerageByRoute(const HullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CERTIFICATE.BROKERAGEBYROUTE", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCertificateRater::rateExcessForTerm(const HullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CERTIFICATE.EXCESSFORTERM", 0.85);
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

double HullCertificateRater::rateDiscountByRoute(const HullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CERTIFICATE.DISCOUNTBYROUTE", 1.00);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double HullCertificateRater::rateCommission(const HullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("HULL_CERTIFICATE.COMMISSION", 0.85);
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

}  // namespace qnm::pricing
