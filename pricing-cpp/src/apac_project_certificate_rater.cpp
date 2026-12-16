// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectCertificateRater::ApacProjectCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project certificate");
    }
}

double ApacProjectCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectCertificateRater::baseRate(const ApacProjectCertificateInput& in) const {
    const double rate = lookup("APAC_PROJECT_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ApacProjectCertificateRater::validate(const ApacProjectCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    return problems;
}

double ApacProjectCertificateRater::rateLevyForTerm(const ApacProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CERTIFICATE.LEVYFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCertificateRater::rateLevy(const ApacProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CERTIFICATE.LEVY", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCertificateRater::rateSurcharge(const ApacProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CERTIFICATE.SURCHARGE", 0.95);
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

double ApacProjectCertificateRater::rateBrokerageByAge(const ApacProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CERTIFICATE.BROKERAGEBYAGE", 0.95);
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

double ApacProjectCertificateRater::rateLevyByRoute(const ApacProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CERTIFICATE.LEVYBYROUTE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCertificateRater::rateLevyByClass(const ApacProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CERTIFICATE.LEVYBYCLASS", 1.25);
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

double ApacProjectCertificateRater::rateExcessByRoute(const ApacProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CERTIFICATE.EXCESSBYROUTE", 1.00);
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

double ApacProjectCertificateRater::rateBrokerage(const ApacProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CERTIFICATE.BROKERAGE", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectCertificateRater::rateSurchargeByAge(const ApacProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CERTIFICATE.SURCHARGEBYAGE", 0.95);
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

double ApacProjectCertificateRater::rateCommission(const ApacProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CERTIFICATE.COMMISSION", 1.10);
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

double ApacProjectCertificateRater::rateSurchargeByRoute(const ApacProjectCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_CERTIFICATE.SURCHARGEBYROUTE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
