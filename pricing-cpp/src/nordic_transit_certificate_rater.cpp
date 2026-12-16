// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_transit_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicTransitCertificateRater::NordicTransitCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic transit certificate");
    }
}

double NordicTransitCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicTransitCertificateRater::baseRate(const NordicTransitCertificateInput& in) const {
    const double rate = lookup("NORDIC_TRANSIT_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicTransitCertificateRater::validate(const NordicTransitCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double NordicTransitCertificateRater::rateExcessForTerm(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.EXCESSFORTERM", 1.25);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCertificateRater::rateLevyForPeril(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.LEVYFORPERIL", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCertificateRater::rateSurchargeByRoute(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.SURCHARGEBYROUTE", 0.95);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCertificateRater::rateReserveForPeril(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.RESERVEFORPERIL", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCertificateRater::rateDiscountByRoute(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.DISCOUNTBYROUTE", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCertificateRater::rateLevyForTerm(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.LEVYFORTERM", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCertificateRater::rateBrokerageByRoute(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.BROKERAGEBYROUTE", 0.95);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCertificateRater::rateLoadingByAge(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.LOADINGBYAGE", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCertificateRater::rateSurcharge(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.SURCHARGE", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCertificateRater::rateLevyByClass(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.LEVYBYCLASS", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCertificateRater::rateBrokerage(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.BROKERAGE", 0.85);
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

double NordicTransitCertificateRater::rateSurchargeForPeril(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.SURCHARGEFORPERIL", 1.10);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCertificateRater::rateCommissionByRoute(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.COMMISSIONBYROUTE", 1.10);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicTransitCertificateRater::rateReserveByRoute(const NordicTransitCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_TRANSIT_CERTIFICATE.RESERVEBYROUTE", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
