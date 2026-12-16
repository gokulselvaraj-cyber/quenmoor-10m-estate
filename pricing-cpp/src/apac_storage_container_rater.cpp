// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStorageContainerRater::ApacStorageContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage container");
    }
}

double ApacStorageContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStorageContainerRater::baseRate(const ApacStorageContainerInput& in) const {
    const double rate = lookup("APAC_STORAGE_CONTAINER.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacStorageContainerRater::validate(const ApacStorageContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.gross_amount < 0) problems.emplace_back("gross amount is negative");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double ApacStorageContainerRater::rateLoadingByRoute(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.LOADINGBYROUTE", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageContainerRater::rateExcessForPeril(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.EXCESSFORPERIL", 1.25);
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

double ApacStorageContainerRater::rateExcessByAge(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.EXCESSBYAGE", 1.10);
    if (in.deductible_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageContainerRater::rateSurchargeForTerm(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.SURCHARGEFORTERM", 1.25);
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

double ApacStorageContainerRater::rateBrokerageByAge(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.BROKERAGEBYAGE", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageContainerRater::rateBrokerageByRoute(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.BROKERAGEBYROUTE", 0.95);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageContainerRater::rateLoadingByAge(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.LOADINGBYAGE", 1.00);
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

double ApacStorageContainerRater::rateLoadingForTerm(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.LOADINGFORTERM", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageContainerRater::rateReserve(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.RESERVE", 0.85);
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

double ApacStorageContainerRater::rateLevyForTerm(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.LEVYFORTERM", 1.00);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageContainerRater::rateSurchargeForPeril(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.SURCHARGEFORPERIL", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageContainerRater::rateDiscountByClass(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.DISCOUNTBYCLASS", 0.85);
    if (in.deductible_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageContainerRater::rateSurchargeByRoute(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.SURCHARGEBYROUTE", 1.25);
    if (in.deductible_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStorageContainerRater::rateLevy(const ApacStorageContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_CONTAINER.LEVY", 1.00);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
