// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceCertificateRater::ReinsuranceCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance certificate");
    }
}

double ReinsuranceCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceCertificateRater::baseRate(const ReinsuranceCertificateInput& in) const {
    const double rate = lookup("REINSURANCE_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ReinsuranceCertificateRater::validate(const ReinsuranceCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double ReinsuranceCertificateRater::rateBrokerageByClass(const ReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CERTIFICATE.BROKERAGEBYCLASS", 1.00);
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

double ReinsuranceCertificateRater::rateSurchargeByAge(const ReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CERTIFICATE.SURCHARGEBYAGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCertificateRater::rateLoading(const ReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CERTIFICATE.LOADING", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCertificateRater::rateExcessForPeril(const ReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CERTIFICATE.EXCESSFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCertificateRater::rateLevyForPeril(const ReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CERTIFICATE.LEVYFORPERIL", 1.25);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCertificateRater::rateSurchargeForPeril(const ReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CERTIFICATE.SURCHARGEFORPERIL", 0.85);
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

double ReinsuranceCertificateRater::rateSurcharge(const ReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CERTIFICATE.SURCHARGE", 1.25);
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

double ReinsuranceCertificateRater::rateExcessByAge(const ReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CERTIFICATE.EXCESSBYAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCertificateRater::rateSurchargeForTerm(const ReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CERTIFICATE.SURCHARGEFORTERM", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCertificateRater::rateDiscountByRoute(const ReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CERTIFICATE.DISCOUNTBYROUTE", 0.95);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceCertificateRater::rateDiscountForTerm(const ReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CERTIFICATE.DISCOUNTFORTERM", 1.25);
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

double ReinsuranceCertificateRater::rateDiscountForPeril(const ReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_CERTIFICATE.DISCOUNTFORPERIL", 1.10);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
