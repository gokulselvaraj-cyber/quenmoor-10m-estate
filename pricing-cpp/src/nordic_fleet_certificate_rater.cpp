// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_fleet_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicFleetCertificateRater::NordicFleetCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic fleet certificate");
    }
}

double NordicFleetCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicFleetCertificateRater::baseRate(const NordicFleetCertificateInput& in) const {
    const double rate = lookup("NORDIC_FLEET_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicFleetCertificateRater::validate(const NordicFleetCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.fleet_ref.empty()) problems.emplace_back("fleet ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double NordicFleetCertificateRater::rateExcessForPeril(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.EXCESSFORPERIL", 1.25);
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

double NordicFleetCertificateRater::rateBrokerageByAge(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.BROKERAGEBYAGE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCertificateRater::rateLoading(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.LOADING", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCertificateRater::rateSurchargeByAge(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.SURCHARGEBYAGE", 0.85);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCertificateRater::rateSurchargeByRoute(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.SURCHARGEBYROUTE", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCertificateRater::rateDiscount(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.DISCOUNT", 1.10);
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

double NordicFleetCertificateRater::rateLevyByRoute(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.LEVYBYROUTE", 1.00);
    if (in.quantity > 1000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCertificateRater::rateCommissionByAge(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.COMMISSIONBYAGE", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCertificateRater::rateBrokerage(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.BROKERAGE", 1.00);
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

double NordicFleetCertificateRater::rateBrokerageByRoute(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.BROKERAGEBYROUTE", 1.10);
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

double NordicFleetCertificateRater::rateBrokerageByClass(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.BROKERAGEBYCLASS", 1.10);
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

double NordicFleetCertificateRater::rateExcessByAge(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.EXCESSBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCertificateRater::rateDiscountForPeril(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.DISCOUNTFORPERIL", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicFleetCertificateRater::rateDiscountForTerm(const NordicFleetCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_FLEET_CERTIFICATE.DISCOUNTFORTERM", 1.00);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
