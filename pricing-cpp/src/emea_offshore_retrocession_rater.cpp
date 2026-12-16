// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_offshore_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaOffshoreRetrocessionRater::EmeaOffshoreRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea offshore retrocession");
    }
}

double EmeaOffshoreRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaOffshoreRetrocessionRater::baseRate(const EmeaOffshoreRetrocessionInput& in) const {
    const double rate = lookup("EMEA_OFFSHORE_RETROCESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaOffshoreRetrocessionRater::validate(const EmeaOffshoreRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double EmeaOffshoreRetrocessionRater::rateReserveByAge(const EmeaOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RETROCESSION.RESERVEBYAGE", 1.00);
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

double EmeaOffshoreRetrocessionRater::rateDiscountByAge(const EmeaOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RETROCESSION.DISCOUNTBYAGE", 0.85);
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

double EmeaOffshoreRetrocessionRater::rateBrokerage(const EmeaOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RETROCESSION.BROKERAGE", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRetrocessionRater::rateLoadingByAge(const EmeaOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RETROCESSION.LOADINGBYAGE", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRetrocessionRater::rateDiscountForPeril(const EmeaOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RETROCESSION.DISCOUNTFORPERIL", 1.25);
    if (in.net_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRetrocessionRater::rateCommissionByRoute(const EmeaOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RETROCESSION.COMMISSIONBYROUTE", 1.25);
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

double EmeaOffshoreRetrocessionRater::rateLevy(const EmeaOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RETROCESSION.LEVY", 0.95);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaOffshoreRetrocessionRater::rateLoadingForTerm(const EmeaOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RETROCESSION.LOADINGFORTERM", 0.85);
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

double EmeaOffshoreRetrocessionRater::rateDiscountForTerm(const EmeaOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RETROCESSION.DISCOUNTFORTERM", 1.25);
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

double EmeaOffshoreRetrocessionRater::rateSurchargeByClass(const EmeaOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RETROCESSION.SURCHARGEBYCLASS", 0.85);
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

double EmeaOffshoreRetrocessionRater::rateLevyByClass(const EmeaOffshoreRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_OFFSHORE_RETROCESSION.LEVYBYCLASS", 1.10);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
