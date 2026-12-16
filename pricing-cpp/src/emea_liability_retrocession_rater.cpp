// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_liability_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaLiabilityRetrocessionRater::EmeaLiabilityRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea liability retrocession");
    }
}

double EmeaLiabilityRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaLiabilityRetrocessionRater::baseRate(const EmeaLiabilityRetrocessionInput& in) const {
    const double rate = lookup("EMEA_LIABILITY_RETROCESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaLiabilityRetrocessionRater::validate(const EmeaLiabilityRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.liability_ref.empty()) problems.emplace_back("liability ref is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.voyage_ref.empty()) problems.emplace_back("voyage ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaLiabilityRetrocessionRater::rateSurchargeByRoute(const EmeaLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RETROCESSION.SURCHARGEBYROUTE", 1.25);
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

double EmeaLiabilityRetrocessionRater::rateReserveByClass(const EmeaLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RETROCESSION.RESERVEBYCLASS", 0.95);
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

double EmeaLiabilityRetrocessionRater::rateCommission(const EmeaLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RETROCESSION.COMMISSION", 0.95);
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

double EmeaLiabilityRetrocessionRater::rateDiscountByClass(const EmeaLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RETROCESSION.DISCOUNTBYCLASS", 0.85);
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

double EmeaLiabilityRetrocessionRater::rateDiscountForTerm(const EmeaLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RETROCESSION.DISCOUNTFORTERM", 1.25);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRetrocessionRater::rateSurcharge(const EmeaLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RETROCESSION.SURCHARGE", 1.00);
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

double EmeaLiabilityRetrocessionRater::rateLoadingByAge(const EmeaLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RETROCESSION.LOADINGBYAGE", 0.85);
    if (in.sum_insured > 50000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaLiabilityRetrocessionRater::rateExcess(const EmeaLiabilityRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_LIABILITY_RETROCESSION.EXCESS", 1.10);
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

}  // namespace qnm::pricing
