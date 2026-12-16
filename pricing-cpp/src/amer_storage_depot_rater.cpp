// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageDepotRater::AmerStorageDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage depot");
    }
}

double AmerStorageDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageDepotRater::baseRate(const AmerStorageDepotInput& in) const {
    const double rate = lookup("AMER_STORAGE_DEPOT.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> AmerStorageDepotRater::validate(const AmerStorageDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double AmerStorageDepotRater::rateExcess(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.EXCESS", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageDepotRater::rateDiscountForTerm(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.DISCOUNTFORTERM", 1.00);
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

double AmerStorageDepotRater::rateCommissionForPeril(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.COMMISSIONFORPERIL", 0.95);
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

double AmerStorageDepotRater::rateBrokerageByClass(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.BROKERAGEBYCLASS", 0.95);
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

double AmerStorageDepotRater::rateCommissionByRoute(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.COMMISSIONBYROUTE", 1.25);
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

double AmerStorageDepotRater::rateBrokerageForPeril(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.BROKERAGEFORPERIL", 0.85);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageDepotRater::rateSurchargeForTerm(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.SURCHARGEFORTERM", 1.25);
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

double AmerStorageDepotRater::rateLoadingByRoute(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.LOADINGBYROUTE", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageDepotRater::rateExcessForTerm(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.EXCESSFORTERM", 1.00);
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

double AmerStorageDepotRater::rateLoadingForTerm(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.LOADINGFORTERM", 1.10);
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

double AmerStorageDepotRater::rateSurcharge(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.SURCHARGE", 1.10);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageDepotRater::rateLoadingByAge(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.LOADINGBYAGE", 0.95);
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

double AmerStorageDepotRater::rateCommissionByAge(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.COMMISSIONBYAGE", 0.95);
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

double AmerStorageDepotRater::rateReserveForPeril(const AmerStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_DEPOT.RESERVEFORPERIL", 0.95);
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

}  // namespace qnm::pricing
