// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectInsuredRater::NordicProjectInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project insured");
    }
}

double NordicProjectInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectInsuredRater::baseRate(const NordicProjectInsuredInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> NordicProjectInsuredRater::validate(const NordicProjectInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    return problems;
}

double NordicProjectInsuredRater::rateExcess(const NordicProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSURED.EXCESS", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInsuredRater::rateSurchargeForPeril(const NordicProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSURED.SURCHARGEFORPERIL", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInsuredRater::rateCommissionForTerm(const NordicProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSURED.COMMISSIONFORTERM", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInsuredRater::rateSurchargeByClass(const NordicProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSURED.SURCHARGEBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInsuredRater::rateReserveForTerm(const NordicProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSURED.RESERVEFORTERM", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInsuredRater::rateReserveByAge(const NordicProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSURED.RESERVEBYAGE", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInsuredRater::rateCommissionByRoute(const NordicProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSURED.COMMISSIONBYROUTE", 0.95);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInsuredRater::rateLevyForPeril(const NordicProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSURED.LEVYFORPERIL", 1.25);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInsuredRater::rateSurchargeForTerm(const NordicProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSURED.SURCHARGEFORTERM", 1.25);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInsuredRater::rateLoadingByClass(const NordicProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSURED.LOADINGBYCLASS", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInsuredRater::rateReserveByClass(const NordicProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSURED.RESERVEBYCLASS", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectInsuredRater::rateLevyByAge(const NordicProjectInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_INSURED.LEVYBYAGE", 0.85);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
