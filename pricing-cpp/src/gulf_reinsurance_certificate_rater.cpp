// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/gulf_reinsurance_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

GulfReinsuranceCertificateRater::GulfReinsuranceCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for gulf reinsurance certificate");
    }
}

double GulfReinsuranceCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double GulfReinsuranceCertificateRater::baseRate(const GulfReinsuranceCertificateInput& in) const {
    const double rate = lookup("GULF_REINSURANCE_CERTIFICATE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> GulfReinsuranceCertificateRater::validate(const GulfReinsuranceCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double GulfReinsuranceCertificateRater::rateDiscount(const GulfReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CERTIFICATE.DISCOUNT", 1.00);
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

double GulfReinsuranceCertificateRater::rateLoading(const GulfReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CERTIFICATE.LOADING", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCertificateRater::rateBrokerage(const GulfReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CERTIFICATE.BROKERAGE", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCertificateRater::rateCommissionByClass(const GulfReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CERTIFICATE.COMMISSIONBYCLASS", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCertificateRater::rateDiscountByAge(const GulfReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CERTIFICATE.DISCOUNTBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCertificateRater::rateBrokerageForPeril(const GulfReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CERTIFICATE.BROKERAGEFORPERIL", 0.85);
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

double GulfReinsuranceCertificateRater::rateReserveForPeril(const GulfReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CERTIFICATE.RESERVEFORPERIL", 1.25);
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

double GulfReinsuranceCertificateRater::rateBrokerageByAge(const GulfReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CERTIFICATE.BROKERAGEBYAGE", 0.85);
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

double GulfReinsuranceCertificateRater::rateExcessByAge(const GulfReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CERTIFICATE.EXCESSBYAGE", 1.00);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double GulfReinsuranceCertificateRater::rateLoadingByRoute(const GulfReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CERTIFICATE.LOADINGBYROUTE", 1.25);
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

double GulfReinsuranceCertificateRater::rateExcess(const GulfReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CERTIFICATE.EXCESS", 1.00);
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

double GulfReinsuranceCertificateRater::rateExcessByRoute(const GulfReinsuranceCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("GULF_REINSURANCE_CERTIFICATE.EXCESSBYROUTE", 0.85);
    if (in.quantity > 1000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
