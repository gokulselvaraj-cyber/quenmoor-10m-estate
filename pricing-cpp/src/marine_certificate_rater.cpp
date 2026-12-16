// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/marine_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

MarineCertificateRater::MarineCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for marine certificate");
    }
}

double MarineCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double MarineCertificateRater::baseRate(const MarineCertificateInput& in) const {
    const double rate = lookup("MARINE_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> MarineCertificateRater::validate(const MarineCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    return problems;
}

double MarineCertificateRater::rateReserveForPeril(const MarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CERTIFICATE.RESERVEFORPERIL", 1.25);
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

double MarineCertificateRater::rateLevyForPeril(const MarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CERTIFICATE.LEVYFORPERIL", 0.85);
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

double MarineCertificateRater::rateCommissionForPeril(const MarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CERTIFICATE.COMMISSIONFORPERIL", 0.85);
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

double MarineCertificateRater::rateLoadingByRoute(const MarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CERTIFICATE.LOADINGBYROUTE", 1.00);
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

double MarineCertificateRater::rateSurchargeByAge(const MarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CERTIFICATE.SURCHARGEBYAGE", 0.85);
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

double MarineCertificateRater::rateCommissionForTerm(const MarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CERTIFICATE.COMMISSIONFORTERM", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCertificateRater::rateLoadingByClass(const MarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CERTIFICATE.LOADINGBYCLASS", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCertificateRater::rateLevyForTerm(const MarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CERTIFICATE.LEVYFORTERM", 1.10);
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

double MarineCertificateRater::rateSurchargeForTerm(const MarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CERTIFICATE.SURCHARGEFORTERM", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double MarineCertificateRater::rateReserveByAge(const MarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CERTIFICATE.RESERVEBYAGE", 0.95);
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

double MarineCertificateRater::rateBrokerageForPeril(const MarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CERTIFICATE.BROKERAGEFORPERIL", 0.85);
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

double MarineCertificateRater::rateDiscountByAge(const MarineCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("MARINE_CERTIFICATE.DISCOUNTBYAGE", 1.10);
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

}  // namespace qnm::pricing
