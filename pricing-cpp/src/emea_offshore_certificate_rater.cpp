// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreCertificateRater::EmeaOffshoreCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore certificate");
    }
}

double EmeaOffshoreCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreCertificateRater::baseRate(const EmeaOffshoreCertificateInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaOffshoreCertificateRater::validate(const EmeaOffshoreCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaOffshoreCertificateRater::rateDiscountByClass(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.DISCOUNTBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCertificateRater::rateLevyForTerm(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.LEVYFORTERM", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCertificateRater::rateDiscountForPeril(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.DISCOUNTFORPERIL", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCertificateRater::rateLoading(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.LOADING", 0.95);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCertificateRater::rateReserveForPeril(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.RESERVEFORPERIL", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCertificateRater::rateLevy(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.LEVY", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCertificateRater::rateReserve(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.RESERVE", 1.00);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCertificateRater::rateReserveByRoute(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.RESERVEBYROUTE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCertificateRater::rateDiscountByAge(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.DISCOUNTBYAGE", 1.10);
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

double EmeaOffshoreCertificateRater::rateBrokerageByClass(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.BROKERAGEBYCLASS", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCertificateRater::rateBrokerageForPeril(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.BROKERAGEFORPERIL", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreCertificateRater::rateExcessByRoute(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.EXCESSBYROUTE", 0.85);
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

double EmeaOffshoreCertificateRater::rateLevyForPeril(const EmeaOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_CERTIFICATE.LEVYFORPERIL", 0.95);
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

}  // namespace qnm::pricing
