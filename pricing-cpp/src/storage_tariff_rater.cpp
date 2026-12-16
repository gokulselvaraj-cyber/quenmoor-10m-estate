// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageTariffRater::StorageTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage tariff");
    }
}

double StorageTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageTariffRater::baseRate(const StorageTariffInput& in) const {
    const double rate = lookup("STORAGE_TARIFF.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> StorageTariffRater::validate(const StorageTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    return problems;
}

double StorageTariffRater::rateSurchargeByAge(const StorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TARIFF.SURCHARGEBYAGE", 1.25);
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

double StorageTariffRater::rateBrokerageByRoute(const StorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TARIFF.BROKERAGEBYROUTE", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageTariffRater::rateExcessByClass(const StorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TARIFF.EXCESSBYCLASS", 0.85);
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

double StorageTariffRater::rateSurcharge(const StorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TARIFF.SURCHARGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageTariffRater::rateLevyForTerm(const StorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TARIFF.LEVYFORTERM", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageTariffRater::rateDiscountByAge(const StorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TARIFF.DISCOUNTBYAGE", 1.25);
    if (in.gross_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageTariffRater::rateBrokerageByAge(const StorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TARIFF.BROKERAGEBYAGE", 1.10);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageTariffRater::rateBrokerage(const StorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TARIFF.BROKERAGE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageTariffRater::rateLevyByClass(const StorageTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_TARIFF.LEVYBYCLASS", 0.85);
    if (in.gross_amount > 1000000) {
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
