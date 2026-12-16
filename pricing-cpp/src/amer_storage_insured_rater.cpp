// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/amer_storage_insured_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

AmerStorageInsuredRater::AmerStorageInsuredRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for amer storage insured");
    }
}

double AmerStorageInsuredRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double AmerStorageInsuredRater::baseRate(const AmerStorageInsuredInput& in) const {
    const double rate = lookup("AMER_STORAGE_INSURED.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> AmerStorageInsuredRater::validate(const AmerStorageInsuredInput& in) const {
    std::vector<std::string> problems;
    if (in.insured_no.empty()) problems.emplace_back("insured no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.reserve_amount < 0) problems.emplace_back("reserve amount is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double AmerStorageInsuredRater::rateLoadingByClass(const AmerStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSURED.LOADINGBYCLASS", 1.00);
    if (in.line_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageInsuredRater::rateSurchargeByAge(const AmerStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSURED.SURCHARGEBYAGE", 0.85);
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

double AmerStorageInsuredRater::rateSurcharge(const AmerStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSURED.SURCHARGE", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageInsuredRater::rateReserveByAge(const AmerStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSURED.RESERVEBYAGE", 0.85);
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

double AmerStorageInsuredRater::rateBrokerageByAge(const AmerStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSURED.BROKERAGEBYAGE", 1.10);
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

double AmerStorageInsuredRater::rateLoadingForPeril(const AmerStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSURED.LOADINGFORPERIL", 1.25);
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

double AmerStorageInsuredRater::rateSurchargeForPeril(const AmerStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSURED.SURCHARGEFORPERIL", 1.00);
    if (in.net_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageInsuredRater::rateBrokerageForPeril(const AmerStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSURED.BROKERAGEFORPERIL", 0.85);
    if (in.line_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double AmerStorageInsuredRater::rateBrokerageByRoute(const AmerStorageInsuredInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("AMER_STORAGE_INSURED.BROKERAGEBYROUTE", 1.25);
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

}  // namespace qnm::pricing
