// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageRetrocessionRater::ApacStorageRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage retrocession");
    }
}

double ApacStorageRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageRetrocessionRater::baseRate(const ApacStorageRetrocessionInput& in) const {
    const double rate = lookup("APAC_STORAGE_RETROCESSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.reserve_amount)) * rate;
}

std::vector<std::string> ApacStorageRetrocessionRater::validate(const ApacStorageRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    return problems;
}

double ApacStorageRetrocessionRater::rateExcess(const ApacStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RETROCESSION.EXCESS", 1.10);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRetrocessionRater::rateLoadingByClass(const ApacStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RETROCESSION.LOADINGBYCLASS", 1.25);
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

double ApacStorageRetrocessionRater::rateCommissionForPeril(const ApacStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RETROCESSION.COMMISSIONFORPERIL", 1.25);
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

double ApacStorageRetrocessionRater::rateSurchargeForTerm(const ApacStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RETROCESSION.SURCHARGEFORTERM", 0.85);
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

double ApacStorageRetrocessionRater::rateExcessByRoute(const ApacStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RETROCESSION.EXCESSBYROUTE", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageRetrocessionRater::rateReserveForPeril(const ApacStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RETROCESSION.RESERVEFORPERIL", 0.85);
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

double ApacStorageRetrocessionRater::rateDiscountByRoute(const ApacStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_RETROCESSION.DISCOUNTBYROUTE", 1.25);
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

}  // namespace qnm::pricing
