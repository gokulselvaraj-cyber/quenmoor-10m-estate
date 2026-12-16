// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_endorsement_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageEndorsementRater::EmeaStorageEndorsementRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage endorsement");
    }
}

double EmeaStorageEndorsementRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageEndorsementRater::baseRate(const EmeaStorageEndorsementInput& in) const {
    const double rate = lookup("EMEA_STORAGE_ENDORSEMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaStorageEndorsementRater::validate(const EmeaStorageEndorsementInput& in) const {
    std::vector<std::string> problems;
    if (in.endorsement_no.empty()) problems.emplace_back("endorsement no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    return problems;
}

double EmeaStorageEndorsementRater::rateLoadingByClass(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.LOADINGBYCLASS", 0.85);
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

double EmeaStorageEndorsementRater::rateLevyByRoute(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.LEVYBYROUTE", 1.00);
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

double EmeaStorageEndorsementRater::rateLoadingByAge(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.LOADINGBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageEndorsementRater::rateCommissionForPeril(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.COMMISSIONFORPERIL", 0.85);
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

double EmeaStorageEndorsementRater::rateBrokerageByRoute(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.BROKERAGEBYROUTE", 1.25);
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

double EmeaStorageEndorsementRater::rateBrokerageForPeril(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.BROKERAGEFORPERIL", 0.85);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageEndorsementRater::rateExcessByAge(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.EXCESSBYAGE", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageEndorsementRater::rateDiscountForTerm(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.DISCOUNTFORTERM", 0.95);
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

double EmeaStorageEndorsementRater::rateDiscountByClass(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.DISCOUNTBYCLASS", 1.00);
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

double EmeaStorageEndorsementRater::rateLevyByAge(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.LEVYBYAGE", 1.25);
    if (in.quantity > 1000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageEndorsementRater::rateCommission(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.COMMISSION", 1.10);
    if (in.quantity > 25000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageEndorsementRater::rateReserveByAge(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.RESERVEBYAGE", 0.85);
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

double EmeaStorageEndorsementRater::rateReserveByRoute(const EmeaStorageEndorsementInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_ENDORSEMENT.RESERVEBYROUTE", 0.85);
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

}  // namespace qnm::pricing
