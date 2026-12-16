// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageRetrocessionRater::AmerStorageRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage retrocession");
    }
}

double AmerStorageRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageRetrocessionRater::baseRate(const AmerStorageRetrocessionInput& in) const {
    const double rate = lookup("AMER_STORAGE_RETROCESSION.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> AmerStorageRetrocessionRater::validate(const AmerStorageRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double AmerStorageRetrocessionRater::rateSurchargeForTerm(const AmerStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RETROCESSION.SURCHARGEFORTERM", 0.85);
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

double AmerStorageRetrocessionRater::rateBrokerageByRoute(const AmerStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RETROCESSION.BROKERAGEBYROUTE", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRetrocessionRater::rateExcessByAge(const AmerStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RETROCESSION.EXCESSBYAGE", 1.00);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRetrocessionRater::rateBrokerageByAge(const AmerStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RETROCESSION.BROKERAGEBYAGE", 0.95);
    if (in.reserve_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRetrocessionRater::rateReserveForPeril(const AmerStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RETROCESSION.RESERVEFORPERIL", 1.25);
    if (in.rate_pct > 1000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRetrocessionRater::rateExcessByRoute(const AmerStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RETROCESSION.EXCESSBYROUTE", 0.85);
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

double AmerStorageRetrocessionRater::rateLoadingByClass(const AmerStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RETROCESSION.LOADINGBYCLASS", 1.00);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRetrocessionRater::rateCommission(const AmerStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RETROCESSION.COMMISSION", 0.95);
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

double AmerStorageRetrocessionRater::rateLoading(const AmerStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RETROCESSION.LOADING", 0.85);
    if (in.reserve_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageRetrocessionRater::rateSurchargeByAge(const AmerStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_RETROCESSION.SURCHARGEBYAGE", 0.95);
    if (in.rate_pct > 1000) {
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
