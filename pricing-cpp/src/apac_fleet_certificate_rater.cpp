// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_fleet_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacFleetCertificateRater::ApacFleetCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac fleet certificate");
    }
}

double ApacFleetCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacFleetCertificateRater::baseRate(const ApacFleetCertificateInput& in) const {
    const double rate = lookup("APAC_FLEET_CERTIFICATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacFleetCertificateRater::validate(const ApacFleetCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    return problems;
}

double ApacFleetCertificateRater::rateLevyByAge(const ApacFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CERTIFICATE.LEVYBYAGE", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCertificateRater::rateLoading(const ApacFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CERTIFICATE.LOADING", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCertificateRater::rateCommissionByAge(const ApacFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CERTIFICATE.COMMISSIONBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCertificateRater::rateLevyForTerm(const ApacFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CERTIFICATE.LEVYFORTERM", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCertificateRater::rateSurchargeByAge(const ApacFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CERTIFICATE.SURCHARGEBYAGE", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCertificateRater::rateDiscount(const ApacFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CERTIFICATE.DISCOUNT", 1.10);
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

double ApacFleetCertificateRater::rateCommissionForPeril(const ApacFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CERTIFICATE.COMMISSIONFORPERIL", 1.25);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacFleetCertificateRater::rateDiscountByClass(const ApacFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_FLEET_CERTIFICATE.DISCOUNTBYCLASS", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
