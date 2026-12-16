// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_reinsurance_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaReinsuranceDepotRater::EmeaReinsuranceDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea reinsurance depot");
    }
}

double EmeaReinsuranceDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaReinsuranceDepotRater::baseRate(const EmeaReinsuranceDepotInput& in) const {
    const double rate = lookup("EMEA_REINSURANCE_DEPOT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaReinsuranceDepotRater::validate(const EmeaReinsuranceDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaReinsuranceDepotRater::rateCommissionForPeril(const EmeaReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEPOT.COMMISSIONFORPERIL", 1.00);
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

double EmeaReinsuranceDepotRater::rateLevy(const EmeaReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEPOT.LEVY", 1.00);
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

double EmeaReinsuranceDepotRater::rateExcessForPeril(const EmeaReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEPOT.EXCESSFORPERIL", 1.00);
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

double EmeaReinsuranceDepotRater::rateDiscountForPeril(const EmeaReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEPOT.DISCOUNTFORPERIL", 1.25);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceDepotRater::rateSurchargeForPeril(const EmeaReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEPOT.SURCHARGEFORPERIL", 0.85);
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

double EmeaReinsuranceDepotRater::rateReserveByRoute(const EmeaReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEPOT.RESERVEBYROUTE", 1.25);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaReinsuranceDepotRater::rateSurchargeByClass(const EmeaReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEPOT.SURCHARGEBYCLASS", 0.85);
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

double EmeaReinsuranceDepotRater::rateSurcharge(const EmeaReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEPOT.SURCHARGE", 0.85);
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

double EmeaReinsuranceDepotRater::rateReserveForPeril(const EmeaReinsuranceDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_REINSURANCE_DEPOT.RESERVEFORPERIL", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
