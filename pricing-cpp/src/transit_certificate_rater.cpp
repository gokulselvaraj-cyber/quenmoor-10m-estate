// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/transit_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

TransitCertificateRater::TransitCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for transit certificate");
    }
}

double TransitCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double TransitCertificateRater::baseRate(const TransitCertificateInput& in) const {
    const double rate = lookup("TRANSIT_CERTIFICATE.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> TransitCertificateRater::validate(const TransitCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double TransitCertificateRater::rateLoadingForPeril(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.LOADINGFORPERIL", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCertificateRater::rateSurchargeByClass(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.SURCHARGEBYCLASS", 1.25);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCertificateRater::rateBrokerageForTerm(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.BROKERAGEFORTERM", 1.25);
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

double TransitCertificateRater::rateCommissionForPeril(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.COMMISSIONFORPERIL", 1.10);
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

double TransitCertificateRater::rateSurchargeByAge(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.SURCHARGEBYAGE", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCertificateRater::rateBrokerageByRoute(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.BROKERAGEBYROUTE", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCertificateRater::rateExcessByClass(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.EXCESSBYCLASS", 1.10);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCertificateRater::rateLoadingForTerm(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.LOADINGFORTERM", 0.85);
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

double TransitCertificateRater::rateLoadingByRoute(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.LOADINGBYROUTE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCertificateRater::rateExcessForTerm(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.EXCESSFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCertificateRater::rateLevyByAge(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.LEVYBYAGE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCertificateRater::rateExcessForPeril(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.EXCESSFORPERIL", 1.10);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCertificateRater::rateExcessByAge(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.EXCESSBYAGE", 0.85);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double TransitCertificateRater::rateSurchargeByRoute(const TransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("TRANSIT_CERTIFICATE.SURCHARGEBYROUTE", 0.95);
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
