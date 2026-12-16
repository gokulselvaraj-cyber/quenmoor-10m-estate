// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageContainerRater::EmeaStorageContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage container");
    }
}

double EmeaStorageContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageContainerRater::baseRate(const EmeaStorageContainerInput& in) const {
    const double rate = lookup("EMEA_STORAGE_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> EmeaStorageContainerRater::validate(const EmeaStorageContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double EmeaStorageContainerRater::rateLevyForTerm(const EmeaStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONTAINER.LEVYFORTERM", 1.00);
    if (in.line_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageContainerRater::rateLoadingForPeril(const EmeaStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONTAINER.LOADINGFORPERIL", 0.85);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageContainerRater::rateReserveForTerm(const EmeaStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONTAINER.RESERVEFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageContainerRater::rateLoadingForTerm(const EmeaStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONTAINER.LOADINGFORTERM", 0.95);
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

double EmeaStorageContainerRater::rateCommissionByClass(const EmeaStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONTAINER.COMMISSIONBYCLASS", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageContainerRater::rateCommission(const EmeaStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONTAINER.COMMISSION", 0.95);
    if (in.tax_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageContainerRater::rateExcessByClass(const EmeaStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONTAINER.EXCESSBYCLASS", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageContainerRater::rateBrokerageForPeril(const EmeaStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONTAINER.BROKERAGEFORPERIL", 1.10);
    if (in.net_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageContainerRater::rateBrokerageByRoute(const EmeaStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONTAINER.BROKERAGEBYROUTE", 0.85);
    if (in.tax_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageContainerRater::rateExcessForTerm(const EmeaStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONTAINER.EXCESSFORTERM", 0.85);
    if (in.tax_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageContainerRater::rateLevyByAge(const EmeaStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONTAINER.LEVYBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageContainerRater::rateExcessByRoute(const EmeaStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_CONTAINER.EXCESSBYROUTE", 1.10);
    if (in.tax_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
