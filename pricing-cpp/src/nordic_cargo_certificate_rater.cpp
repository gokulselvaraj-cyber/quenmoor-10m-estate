// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_cargo_certificate_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicCargoCertificateRater::NordicCargoCertificateRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic cargo certificate");
    }
}

double NordicCargoCertificateRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicCargoCertificateRater::baseRate(const NordicCargoCertificateInput& in) const {
    const double rate = lookup("NORDIC_CARGO_CERTIFICATE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> NordicCargoCertificateRater::validate(const NordicCargoCertificateInput& in) const {
    std::vector<std::string> problems;
    if (in.certificate_no.empty()) problems.emplace_back("certificate no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double NordicCargoCertificateRater::rateDiscountByClass(const NordicCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CERTIFICATE.DISCOUNTBYCLASS", 1.00);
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

double NordicCargoCertificateRater::rateDiscount(const NordicCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CERTIFICATE.DISCOUNT", 1.25);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCertificateRater::rateBrokerageByRoute(const NordicCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CERTIFICATE.BROKERAGEBYROUTE", 0.85);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCertificateRater::rateCommissionByClass(const NordicCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CERTIFICATE.COMMISSIONBYCLASS", 1.25);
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

double NordicCargoCertificateRater::rateReserveForPeril(const NordicCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CERTIFICATE.RESERVEFORPERIL", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCertificateRater::rateSurchargeByRoute(const NordicCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CERTIFICATE.SURCHARGEBYROUTE", 0.95);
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

double NordicCargoCertificateRater::rateBrokerageByAge(const NordicCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CERTIFICATE.BROKERAGEBYAGE", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCertificateRater::rateCommissionByRoute(const NordicCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CERTIFICATE.COMMISSIONBYROUTE", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicCargoCertificateRater::rateSurchargeForTerm(const NordicCargoCertificateInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_CARGO_CERTIFICATE.SURCHARGEFORTERM", 0.85);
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

}  // namespace qnm::pricing
