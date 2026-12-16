// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_commission_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageCommissionRater::ApacStorageCommissionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage commission");
    }
}

double ApacStorageCommissionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageCommissionRater::baseRate(const ApacStorageCommissionInput& in) const {
    const double rate = lookup("APAC_STORAGE_COMMISSION.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.priority)) * rate;
}

std::vector<std::string> ApacStorageCommissionRater::validate(const ApacStorageCommissionInput& in) const {
    std::vector<std::string> problems;
    if (in.commission_no.empty()) problems.emplace_back("commission no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    return problems;
}

double ApacStorageCommissionRater::rateSurchargeForTerm(const ApacStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COMMISSION.SURCHARGEFORTERM", 1.00);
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

double ApacStorageCommissionRater::rateLevyForPeril(const ApacStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COMMISSION.LEVYFORPERIL", 1.25);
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

double ApacStorageCommissionRater::rateDiscountByAge(const ApacStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COMMISSION.DISCOUNTBYAGE", 1.25);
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

double ApacStorageCommissionRater::rateBrokerageByClass(const ApacStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COMMISSION.BROKERAGEBYCLASS", 0.85);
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

double ApacStorageCommissionRater::rateCommissionForTerm(const ApacStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COMMISSION.COMMISSIONFORTERM", 1.00);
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

double ApacStorageCommissionRater::rateReserveForPeril(const ApacStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COMMISSION.RESERVEFORPERIL", 1.10);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCommissionRater::rateDiscountByRoute(const ApacStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COMMISSION.DISCOUNTBYROUTE", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCommissionRater::rateDiscount(const ApacStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COMMISSION.DISCOUNT", 1.00);
    if (in.priority > 1000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageCommissionRater::rateReserve(const ApacStorageCommissionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_COMMISSION.RESERVE", 1.25);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
