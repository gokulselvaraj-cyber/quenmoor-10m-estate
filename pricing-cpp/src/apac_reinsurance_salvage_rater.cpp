// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_reinsurance_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacReinsuranceSalvageRater::ApacReinsuranceSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac reinsurance salvage");
    }
}

double ApacReinsuranceSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacReinsuranceSalvageRater::baseRate(const ApacReinsuranceSalvageInput& in) const {
    const double rate = lookup("APAC_REINSURANCE_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.net_amount)) * rate;
}

std::vector<std::string> ApacReinsuranceSalvageRater::validate(const ApacReinsuranceSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacReinsuranceSalvageRater::rateLoadingByAge(const ApacReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SALVAGE.LOADINGBYAGE", 1.00);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSalvageRater::rateCommissionByRoute(const ApacReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SALVAGE.COMMISSIONBYROUTE", 0.95);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSalvageRater::rateReserveByAge(const ApacReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SALVAGE.RESERVEBYAGE", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSalvageRater::rateSurchargeByRoute(const ApacReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SALVAGE.SURCHARGEBYROUTE", 0.85);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSalvageRater::rateBrokerageForPeril(const ApacReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SALVAGE.BROKERAGEFORPERIL", 1.00);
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

double ApacReinsuranceSalvageRater::rateLoadingByRoute(const ApacReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SALVAGE.LOADINGBYROUTE", 1.00);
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

double ApacReinsuranceSalvageRater::rateDiscountByClass(const ApacReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SALVAGE.DISCOUNTBYCLASS", 1.25);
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

double ApacReinsuranceSalvageRater::rateCommissionByAge(const ApacReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SALVAGE.COMMISSIONBYAGE", 1.25);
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

double ApacReinsuranceSalvageRater::rateLoadingByClass(const ApacReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SALVAGE.LOADINGBYCLASS", 1.00);
    if (in.net_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacReinsuranceSalvageRater::rateLoading(const ApacReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SALVAGE.LOADING", 0.95);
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

double ApacReinsuranceSalvageRater::rateBrokerageByAge(const ApacReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_REINSURANCE_SALVAGE.BROKERAGEBYAGE", 0.85);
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

}  // namespace qnm::pricing
