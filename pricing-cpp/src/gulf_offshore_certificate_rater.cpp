// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_offshore_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfOffshoreCertificateRater::GulfOffshoreCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf offshore certificate");
    }
}

double GulfOffshoreCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfOffshoreCertificateRater::baseRate(const GulfOffshoreCertificateInput& in) const {
    const double rate = lookup("GULF_OFFSHORE_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> GulfOffshoreCertificateRater::validate(const GulfOffshoreCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double GulfOffshoreCertificateRater::rateReserveByRoute(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.RESERVEBYROUTE", 1.00);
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

double GulfOffshoreCertificateRater::rateLoading(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.LOADING", 1.00);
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

double GulfOffshoreCertificateRater::rateExcessByRoute(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.EXCESSBYROUTE", 1.10);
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

double GulfOffshoreCertificateRater::rateBrokerageForTerm(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.BROKERAGEFORTERM", 1.10);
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

double GulfOffshoreCertificateRater::rateCommissionByAge(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.COMMISSIONBYAGE", 1.25);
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

double GulfOffshoreCertificateRater::rateDiscountForTerm(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.DISCOUNTFORTERM", 0.95);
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

double GulfOffshoreCertificateRater::rateReserveForPeril(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.RESERVEFORPERIL", 0.95);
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

double GulfOffshoreCertificateRater::rateLevyByAge(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.LEVYBYAGE", 1.00);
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

double GulfOffshoreCertificateRater::rateDiscountByRoute(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.DISCOUNTBYROUTE", 1.10);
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

double GulfOffshoreCertificateRater::rateBrokerage(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.BROKERAGE", 1.10);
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

double GulfOffshoreCertificateRater::rateCommission(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.COMMISSION", 1.10);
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

double GulfOffshoreCertificateRater::rateDiscount(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.DISCOUNT", 0.85);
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

double GulfOffshoreCertificateRater::rateLoadingByAge(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.LOADINGBYAGE", 1.10);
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

double GulfOffshoreCertificateRater::rateSurchargeForTerm(const GulfOffshoreCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_OFFSHORE_CERTIFICATE.SURCHARGEFORTERM", 1.00);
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

}  // namespace qnm::pricing
