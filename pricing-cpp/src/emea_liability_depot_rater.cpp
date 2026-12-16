// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityDepotRater::EmeaLiabilityDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability depot");
    }
}

double EmeaLiabilityDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityDepotRater::baseRate(const EmeaLiabilityDepotInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_DEPOT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> EmeaLiabilityDepotRater::validate(const EmeaLiabilityDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    return problems;
}

double EmeaLiabilityDepotRater::rateLevyByAge(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.LEVYBYAGE", 1.00);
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

double EmeaLiabilityDepotRater::rateCommissionByClass(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.COMMISSIONBYCLASS", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityDepotRater::rateLoadingForPeril(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.LOADINGFORPERIL", 0.95);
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

double EmeaLiabilityDepotRater::rateSurchargeByAge(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.SURCHARGEBYAGE", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityDepotRater::rateReserveForPeril(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.RESERVEFORPERIL", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityDepotRater::rateLoadingByClass(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.LOADINGBYCLASS", 1.00);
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

double EmeaLiabilityDepotRater::rateBrokerageForPeril(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.BROKERAGEFORPERIL", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityDepotRater::rateExcess(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.EXCESS", 1.25);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityDepotRater::rateLoadingByAge(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.LOADINGBYAGE", 0.95);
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

double EmeaLiabilityDepotRater::rateDiscountForTerm(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.DISCOUNTFORTERM", 1.00);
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

double EmeaLiabilityDepotRater::rateSurchargeByClass(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.SURCHARGEBYCLASS", 1.25);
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

double EmeaLiabilityDepotRater::rateDiscount(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.DISCOUNT", 1.00);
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

double EmeaLiabilityDepotRater::rateExcessByAge(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.EXCESSBYAGE", 0.95);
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

double EmeaLiabilityDepotRater::rateLoadingForTerm(const EmeaLiabilityDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_DEPOT.LOADINGFORTERM", 1.00);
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

}  // namespace qnm::pricing
