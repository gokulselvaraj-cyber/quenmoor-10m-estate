// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/storage_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

StorageBordereauRater::StorageBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for storage bordereau");
    }
}

double StorageBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double StorageBordereauRater::baseRate(const StorageBordereauInput& in) const {
    const double rate = lookup("STORAGE_BORDEREAU.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> StorageBordereauRater::validate(const StorageBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double StorageBordereauRater::rateBrokerage(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.BROKERAGE", 1.25);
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

double StorageBordereauRater::rateCommissionByAge(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.COMMISSIONBYAGE", 1.10);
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

double StorageBordereauRater::rateBrokerageByRoute(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.BROKERAGEBYROUTE", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageBordereauRater::rateCommission(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.COMMISSION", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageBordereauRater::rateSurchargeByRoute(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.SURCHARGEBYROUTE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageBordereauRater::rateExcessForPeril(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.EXCESSFORPERIL", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageBordereauRater::rateReserveByRoute(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.RESERVEBYROUTE", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageBordereauRater::rateSurcharge(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.SURCHARGE", 0.85);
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

double StorageBordereauRater::rateCommissionForTerm(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.COMMISSIONFORTERM", 1.25);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageBordereauRater::rateDiscountByRoute(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.DISCOUNTBYROUTE", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageBordereauRater::rateExcessForTerm(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.EXCESSFORTERM", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageBordereauRater::rateLoadingForTerm(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.LOADINGFORTERM", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double StorageBordereauRater::rateSurchargeByAge(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.SURCHARGEBYAGE", 0.95);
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

double StorageBordereauRater::rateLevyByRoute(const StorageBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("STORAGE_BORDEREAU.LEVYBYROUTE", 0.85);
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

}  // namespace qnm::pricing
