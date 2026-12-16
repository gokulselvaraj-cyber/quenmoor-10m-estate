// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_hull_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicHullCertificateRater::NordicHullCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic hull certificate");
    }
}

double NordicHullCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicHullCertificateRater::baseRate(const NordicHullCertificateInput& in) const {
    const double rate = lookup("NORDIC_HULL_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> NordicHullCertificateRater::validate(const NordicHullCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.hull_ref.empty()) problems.emplace_back("hull ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicHullCertificateRater::rateExcessForPeril(const NordicHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CERTIFICATE.EXCESSFORPERIL", 1.25);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCertificateRater::rateReserveForTerm(const NordicHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CERTIFICATE.RESERVEFORTERM", 1.25);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCertificateRater::rateLevyByAge(const NordicHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CERTIFICATE.LEVYBYAGE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCertificateRater::rateSurchargeForTerm(const NordicHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CERTIFICATE.SURCHARGEFORTERM", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCertificateRater::rateReserveByRoute(const NordicHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CERTIFICATE.RESERVEBYROUTE", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCertificateRater::rateLoadingByAge(const NordicHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CERTIFICATE.LOADINGBYAGE", 1.25);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCertificateRater::rateExcessByRoute(const NordicHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CERTIFICATE.EXCESSBYROUTE", 1.00);
    if (in.exposure_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicHullCertificateRater::rateExcess(const NordicHullCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_HULL_CERTIFICATE.EXCESS", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
