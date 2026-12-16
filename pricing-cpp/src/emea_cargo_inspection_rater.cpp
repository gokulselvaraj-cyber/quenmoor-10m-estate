// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_inspection_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoInspectionRater::EmeaCargoInspectionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo inspection");
    }
}

double EmeaCargoInspectionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoInspectionRater::baseRate(const EmeaCargoInspectionInput& in) const {
    const double rate = lookup("EMEA_CARGO_INSPECTION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> EmeaCargoInspectionRater::validate(const EmeaCargoInspectionInput& in) const {
    std::vector<std::string> problems;
    if (in.inspection_no.empty()) problems.emplace_back("inspection no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    return problems;
}

double EmeaCargoInspectionRater::rateCommissionForPeril(const EmeaCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSPECTION.COMMISSIONFORPERIL", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInspectionRater::rateLoading(const EmeaCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSPECTION.LOADING", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInspectionRater::rateCommissionByClass(const EmeaCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSPECTION.COMMISSIONBYCLASS", 1.00);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInspectionRater::rateExcessForPeril(const EmeaCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSPECTION.EXCESSFORPERIL", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInspectionRater::rateSurchargeByRoute(const EmeaCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSPECTION.SURCHARGEBYROUTE", 0.95);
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

double EmeaCargoInspectionRater::rateSurcharge(const EmeaCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSPECTION.SURCHARGE", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInspectionRater::rateReserveForPeril(const EmeaCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSPECTION.RESERVEFORPERIL", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInspectionRater::rateExcessByAge(const EmeaCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSPECTION.EXCESSBYAGE", 1.00);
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

double EmeaCargoInspectionRater::rateReserveByRoute(const EmeaCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSPECTION.RESERVEBYROUTE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoInspectionRater::rateLoadingForPeril(const EmeaCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSPECTION.LOADINGFORPERIL", 0.85);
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

double EmeaCargoInspectionRater::rateBrokerageForTerm(const EmeaCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSPECTION.BROKERAGEFORTERM", 1.10);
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

double EmeaCargoInspectionRater::rateLevy(const EmeaCargoInspectionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_INSPECTION.LEVY", 1.25);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
