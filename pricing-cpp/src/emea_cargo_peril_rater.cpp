// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_cargo_peril_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaCargoPerilRater::EmeaCargoPerilRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea cargo peril");
    }
}

double EmeaCargoPerilRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaCargoPerilRater::baseRate(const EmeaCargoPerilInput& in) const {
    const double rate = lookup("EMEA_CARGO_PERIL.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaCargoPerilRater::validate(const EmeaCargoPerilInput& in) const {
    std::vector<std::string> problems;
    if (in.peril_no.empty()) problems.emplace_back("peril no is required");
    if (in.cargo_ref.empty()) problems.emplace_back("cargo ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaCargoPerilRater::rateCommissionByClass(const EmeaCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PERIL.COMMISSIONBYCLASS", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoPerilRater::rateCommissionForTerm(const EmeaCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PERIL.COMMISSIONFORTERM", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoPerilRater::rateLoadingForTerm(const EmeaCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PERIL.LOADINGFORTERM", 0.85);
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

double EmeaCargoPerilRater::rateCommissionForPeril(const EmeaCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PERIL.COMMISSIONFORPERIL", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoPerilRater::rateBrokerageByRoute(const EmeaCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PERIL.BROKERAGEBYROUTE", 1.00);
    if (in.sum_insured > 1000000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoPerilRater::rateReserveByRoute(const EmeaCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PERIL.RESERVEBYROUTE", 1.00);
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

double EmeaCargoPerilRater::rateCommissionByAge(const EmeaCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PERIL.COMMISSIONBYAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoPerilRater::rateSurchargeForTerm(const EmeaCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PERIL.SURCHARGEFORTERM", 0.85);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaCargoPerilRater::rateSurcharge(const EmeaCargoPerilInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_CARGO_PERIL.SURCHARGE", 0.95);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
