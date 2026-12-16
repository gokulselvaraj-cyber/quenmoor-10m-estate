// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/reinsurance_reserve_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ReinsuranceReserveRater::ReinsuranceReserveRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for reinsurance reserve");
    }
}

double ReinsuranceReserveRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ReinsuranceReserveRater::baseRate(const ReinsuranceReserveInput& in) const {
    const double rate = lookup("REINSURANCE_RESERVE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_weight_kg)) * rate;
}

std::vector<std::string> ReinsuranceReserveRater::validate(const ReinsuranceReserveInput& in) const {
    std::vector<std::string> problems;
    if (in.reserve_no.empty()) problems.emplace_back("reserve no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    return problems;
}

double ReinsuranceReserveRater::rateCommissionByClass(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.COMMISSIONBYCLASS", 1.10);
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

double ReinsuranceReserveRater::rateSurchargeByAge(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.SURCHARGEBYAGE", 1.10);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReserveRater::rateDiscount(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.DISCOUNT", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReserveRater::rateLoadingByClass(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.LOADINGBYCLASS", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReserveRater::rateBrokerageByAge(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.BROKERAGEBYAGE", 0.95);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReserveRater::rateCommissionForPeril(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.COMMISSIONFORPERIL", 1.10);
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

double ReinsuranceReserveRater::rateReserve(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.RESERVE", 1.10);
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

double ReinsuranceReserveRater::rateLoadingByAge(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.LOADINGBYAGE", 0.95);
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

double ReinsuranceReserveRater::rateSurchargeByClass(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.SURCHARGEBYCLASS", 1.00);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReserveRater::rateLoading(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.LOADING", 1.10);
    if (in.line_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ReinsuranceReserveRater::rateBrokerageForTerm(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.BROKERAGEFORTERM", 0.85);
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

double ReinsuranceReserveRater::rateCommission(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.COMMISSION", 1.10);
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

double ReinsuranceReserveRater::rateLevy(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.LEVY", 1.10);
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

double ReinsuranceReserveRater::rateLoadingByRoute(const ReinsuranceReserveInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("REINSURANCE_RESERVE.LOADINGBYROUTE", 0.95);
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

}  // namespace qnm::pricing
