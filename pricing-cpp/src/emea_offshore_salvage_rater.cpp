// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreSalvageRater::EmeaOffshoreSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore salvage");
    }
}

double EmeaOffshoreSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreSalvageRater::baseRate(const EmeaOffshoreSalvageInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_SALVAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaOffshoreSalvageRater::validate(const EmeaOffshoreSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double EmeaOffshoreSalvageRater::rateBrokerageByClass(const EmeaOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SALVAGE.BROKERAGEBYCLASS", 0.85);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSalvageRater::rateSurchargeForTerm(const EmeaOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SALVAGE.SURCHARGEFORTERM", 1.10);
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

double EmeaOffshoreSalvageRater::rateReserveByRoute(const EmeaOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SALVAGE.RESERVEBYROUTE", 0.95);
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

double EmeaOffshoreSalvageRater::rateLevyForPeril(const EmeaOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SALVAGE.LEVYFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSalvageRater::rateReserve(const EmeaOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SALVAGE.RESERVE", 0.95);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreSalvageRater::rateBrokerage(const EmeaOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_SALVAGE.BROKERAGE", 0.85);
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

}  // namespace qnm::pricing
