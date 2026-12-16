// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageTariffRater::EmeaStorageTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage tariff");
    }
}

double EmeaStorageTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageTariffRater::baseRate(const EmeaStorageTariffInput& in) const {
    const double rate = lookup("EMEA_STORAGE_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> EmeaStorageTariffRater::validate(const EmeaStorageTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double EmeaStorageTariffRater::rateLoadingForPeril(const EmeaStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_TARIFF.LOADINGFORPERIL", 0.85);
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

double EmeaStorageTariffRater::rateLevyForPeril(const EmeaStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_TARIFF.LEVYFORPERIL", 0.85);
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

double EmeaStorageTariffRater::rateBrokerageByClass(const EmeaStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_TARIFF.BROKERAGEBYCLASS", 1.25);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageTariffRater::rateCommissionForPeril(const EmeaStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_TARIFF.COMMISSIONFORPERIL", 1.25);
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

double EmeaStorageTariffRater::rateLevyByRoute(const EmeaStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_TARIFF.LEVYBYROUTE", 1.00);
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

double EmeaStorageTariffRater::rateCommissionForTerm(const EmeaStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_TARIFF.COMMISSIONFORTERM", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageTariffRater::rateBrokerageForTerm(const EmeaStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_TARIFF.BROKERAGEFORTERM", 1.10);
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

double EmeaStorageTariffRater::rateLoadingForTerm(const EmeaStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_TARIFF.LOADINGFORTERM", 0.95);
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

double EmeaStorageTariffRater::rateReserveByRoute(const EmeaStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_TARIFF.RESERVEBYROUTE", 0.95);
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

double EmeaStorageTariffRater::rateReserveByClass(const EmeaStorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_TARIFF.RESERVEBYCLASS", 0.95);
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

}  // namespace qnm::pricing
