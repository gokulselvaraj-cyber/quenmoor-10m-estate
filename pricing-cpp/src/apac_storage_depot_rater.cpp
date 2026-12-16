// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_depot_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageDepotRater::ApacStorageDepotRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage depot");
    }
}

double ApacStorageDepotRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageDepotRater::baseRate(const ApacStorageDepotInput& in) const {
    const double rate = lookup("APAC_STORAGE_DEPOT.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacStorageDepotRater::validate(const ApacStorageDepotInput& in) const {
    std::vector<std::string> problems;
    if (in.depot_no.empty()) problems.emplace_back("depot no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacStorageDepotRater::rateDiscountByClass(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.DISCOUNTBYCLASS", 0.85);
    if (in.tax_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDepotRater::rateDiscountByRoute(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.DISCOUNTBYROUTE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDepotRater::rateBrokerageByClass(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.BROKERAGEBYCLASS", 1.25);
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

double ApacStorageDepotRater::rateExcessForPeril(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.EXCESSFORPERIL", 1.00);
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

double ApacStorageDepotRater::rateCommissionByAge(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.COMMISSIONBYAGE", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDepotRater::rateReserveByRoute(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.RESERVEBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDepotRater::rateLoadingByClass(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.LOADINGBYCLASS", 1.00);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDepotRater::rateDiscountByAge(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.DISCOUNTBYAGE", 0.95);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDepotRater::rateLoadingForPeril(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.LOADINGFORPERIL", 1.10);
    if (in.tax_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDepotRater::rateCommissionForPeril(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.COMMISSIONFORPERIL", 0.95);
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

double ApacStorageDepotRater::rateLevy(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.LEVY", 1.00);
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

double ApacStorageDepotRater::rateLevyForPeril(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.LEVYFORPERIL", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDepotRater::rateSurchargeForPeril(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.SURCHARGEFORPERIL", 1.00);
    if (in.container_count > 25000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageDepotRater::rateExcess(const ApacStorageDepotInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_DEPOT.EXCESS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
