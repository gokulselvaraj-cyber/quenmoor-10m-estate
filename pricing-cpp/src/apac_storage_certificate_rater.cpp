// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageCertificateRater::ApacStorageCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage certificate");
    }
}

double ApacStorageCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageCertificateRater::baseRate(const ApacStorageCertificateInput& in) const {
    const double rate = lookup("APAC_STORAGE_CERTIFICATE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacStorageCertificateRater::validate(const ApacStorageCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    return problems;
}

double ApacStorageCertificateRater::rateLoadingByRoute(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.LOADINGBYROUTE", 1.00);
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

double ApacStorageCertificateRater::rateSurchargeForPeril(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.SURCHARGEFORPERIL", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCertificateRater::rateReserveByRoute(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.RESERVEBYROUTE", 1.25);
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

double ApacStorageCertificateRater::rateExcessByClass(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.EXCESSBYCLASS", 1.00);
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

double ApacStorageCertificateRater::rateExcessForPeril(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.EXCESSFORPERIL", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCertificateRater::rateExcessByAge(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.EXCESSBYAGE", 0.95);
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

double ApacStorageCertificateRater::rateLevyByClass(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.LEVYBYCLASS", 1.25);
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

double ApacStorageCertificateRater::rateSurchargeByAge(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.SURCHARGEBYAGE", 1.00);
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

double ApacStorageCertificateRater::rateBrokerageByRoute(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.BROKERAGEBYROUTE", 1.00);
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

double ApacStorageCertificateRater::rateLoadingByAge(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.LOADINGBYAGE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCertificateRater::rateDiscountByAge(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.DISCOUNTBYAGE", 0.85);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCertificateRater::rateLevyForPeril(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.LEVYFORPERIL", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCertificateRater::rateBrokerageForPeril(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.BROKERAGEFORPERIL", 1.00);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCertificateRater::rateSurcharge(const ApacStorageCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CERTIFICATE.SURCHARGE", 0.85);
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
