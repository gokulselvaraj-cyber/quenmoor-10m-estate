// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_excess_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageExcessRater::ApacStorageExcessRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage excess");
    }
}

double ApacStorageExcessRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageExcessRater::baseRate(const ApacStorageExcessInput& in) const {
    const double rate = lookup("APAC_STORAGE_EXCESS.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacStorageExcessRater::validate(const ApacStorageExcessInput& in) const {
    std::vector<std::string> problems;
    if (in.excess_no.empty()) problems.emplace_back("excess no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacStorageExcessRater::rateCommissionForTerm(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.COMMISSIONFORTERM", 1.25);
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

double ApacStorageExcessRater::rateCommissionByClass(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.COMMISSIONBYCLASS", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageExcessRater::rateLevyForTerm(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.LEVYFORTERM", 1.10);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageExcessRater::rateBrokerageByAge(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.BROKERAGEBYAGE", 0.85);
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

double ApacStorageExcessRater::rateLevyByAge(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.LEVYBYAGE", 1.00);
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

double ApacStorageExcessRater::rateExcessByClass(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.EXCESSBYCLASS", 1.10);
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

double ApacStorageExcessRater::rateCommissionByAge(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.COMMISSIONBYAGE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageExcessRater::rateSurchargeByRoute(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.SURCHARGEBYROUTE", 0.85);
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

double ApacStorageExcessRater::rateLoadingForPeril(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.LOADINGFORPERIL", 1.00);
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

double ApacStorageExcessRater::rateBrokerageForPeril(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.BROKERAGEFORPERIL", 1.00);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageExcessRater::rateLoading(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.LOADING", 0.95);
    if (in.rate_pct > 1000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageExcessRater::rateSurchargeByClass(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.SURCHARGEBYCLASS", 1.10);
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

double ApacStorageExcessRater::rateSurchargeForPeril(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.SURCHARGEFORPERIL", 1.00);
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

double ApacStorageExcessRater::rateSurchargeForTerm(const ApacStorageExcessInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_EXCESS.SURCHARGEFORTERM", 0.95);
    if (in.rate_pct > 25000000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
