// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/offshore_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

OffshoreInstalmentRater::OffshoreInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for offshore instalment");
    }
}

double OffshoreInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double OffshoreInstalmentRater::baseRate(const OffshoreInstalmentInput& in) const {
    const double rate = lookup("OFFSHORE_INSTALMENT.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> OffshoreInstalmentRater::validate(const OffshoreInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double OffshoreInstalmentRater::rateCommissionByClass(const OffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSTALMENT.COMMISSIONBYCLASS", 1.25);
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

double OffshoreInstalmentRater::rateLevyByRoute(const OffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSTALMENT.LEVYBYROUTE", 0.95);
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

double OffshoreInstalmentRater::rateReserveForPeril(const OffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSTALMENT.RESERVEFORPERIL", 0.85);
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

double OffshoreInstalmentRater::rateExcessByRoute(const OffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSTALMENT.EXCESSBYROUTE", 1.00);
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

double OffshoreInstalmentRater::rateLevyForTerm(const OffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSTALMENT.LEVYFORTERM", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreInstalmentRater::rateSurchargeByAge(const OffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSTALMENT.SURCHARGEBYAGE", 0.85);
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

double OffshoreInstalmentRater::rateBrokerage(const OffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSTALMENT.BROKERAGE", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreInstalmentRater::rateReserveByAge(const OffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSTALMENT.RESERVEBYAGE", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double OffshoreInstalmentRater::rateBrokerageByClass(const OffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSTALMENT.BROKERAGEBYCLASS", 1.00);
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

double OffshoreInstalmentRater::rateSurchargeForPeril(const OffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSTALMENT.SURCHARGEFORPERIL", 0.85);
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

double OffshoreInstalmentRater::rateBrokerageByRoute(const OffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSTALMENT.BROKERAGEBYROUTE", 0.85);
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

double OffshoreInstalmentRater::rateCommissionForTerm(const OffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("OFFSHORE_INSTALMENT.COMMISSIONFORTERM", 1.00);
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

}  // namespace qnm::pricing
