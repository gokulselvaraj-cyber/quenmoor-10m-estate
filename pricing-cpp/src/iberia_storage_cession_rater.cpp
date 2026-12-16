// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_storage_cession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaStorageCessionRater::IberiaStorageCessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia storage cession");
    }
}

double IberiaStorageCessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaStorageCessionRater::baseRate(const IberiaStorageCessionInput& in) const {
    const double rate = lookup("IBERIA_STORAGE_CESSION.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaStorageCessionRater::validate(const IberiaStorageCessionInput& in) const {
    std::vector<std::string> problems;
    if (in.cession_no.empty()) problems.emplace_back("cession no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double IberiaStorageCessionRater::rateExcessByClass(const IberiaStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CESSION.EXCESSBYCLASS", 0.85);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCessionRater::rateBrokerageByRoute(const IberiaStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CESSION.BROKERAGEBYROUTE", 0.85);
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

double IberiaStorageCessionRater::rateLevy(const IberiaStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CESSION.LEVY", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCessionRater::rateBrokerageByClass(const IberiaStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CESSION.BROKERAGEBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCessionRater::rateSurchargeByRoute(const IberiaStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CESSION.SURCHARGEBYROUTE", 0.95);
    if (in.deductible_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCessionRater::rateSurchargeByClass(const IberiaStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CESSION.SURCHARGEBYCLASS", 0.95);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCessionRater::rateSurchargeForPeril(const IberiaStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CESSION.SURCHARGEFORPERIL", 1.25);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCessionRater::rateReserveByClass(const IberiaStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CESSION.RESERVEBYCLASS", 1.10);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaStorageCessionRater::rateBrokerageByAge(const IberiaStorageCessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_STORAGE_CESSION.BROKERAGEBYAGE", 0.95);
    if (in.priority > 1000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
