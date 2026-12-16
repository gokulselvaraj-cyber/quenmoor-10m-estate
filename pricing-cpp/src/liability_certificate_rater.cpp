// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/liability_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

LiabilityCertificateRater::LiabilityCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for liability certificate");
    }
}

double LiabilityCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double LiabilityCertificateRater::baseRate(const LiabilityCertificateInput& in) const {
    const double rate = lookup("LIABILITY_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> LiabilityCertificateRater::validate(const LiabilityCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    return problems;
}

double LiabilityCertificateRater::rateSurchargeByClass(const LiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CERTIFICATE.SURCHARGEBYCLASS", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCertificateRater::rateBrokerageByClass(const LiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CERTIFICATE.BROKERAGEBYCLASS", 0.85);
    if (in.priority > 1000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCertificateRater::rateCommissionByAge(const LiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CERTIFICATE.COMMISSIONBYAGE", 1.00);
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

double LiabilityCertificateRater::rateReserveByClass(const LiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CERTIFICATE.RESERVEBYCLASS", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCertificateRater::rateLevyByClass(const LiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CERTIFICATE.LEVYBYCLASS", 1.10);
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

double LiabilityCertificateRater::rateLevyForTerm(const LiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CERTIFICATE.LEVYFORTERM", 0.85);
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

double LiabilityCertificateRater::rateDiscount(const LiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CERTIFICATE.DISCOUNT", 0.95);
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

double LiabilityCertificateRater::rateLoading(const LiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CERTIFICATE.LOADING", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double LiabilityCertificateRater::rateDiscountForPeril(const LiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CERTIFICATE.DISCOUNTFORPERIL", 0.85);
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

double LiabilityCertificateRater::rateBrokerage(const LiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CERTIFICATE.BROKERAGE", 0.95);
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

double LiabilityCertificateRater::rateCommissionForTerm(const LiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CERTIFICATE.COMMISSIONFORTERM", 1.00);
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

double LiabilityCertificateRater::rateSurchargeForTerm(const LiabilityCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("LIABILITY_CERTIFICATE.SURCHARGEFORTERM", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
