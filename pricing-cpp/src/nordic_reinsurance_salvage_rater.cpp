// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_reinsurance_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicReinsuranceSalvageRater::NordicReinsuranceSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic reinsurance salvage");
    }
}

double NordicReinsuranceSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicReinsuranceSalvageRater::baseRate(const NordicReinsuranceSalvageInput& in) const {
    const double rate = lookup("NORDIC_REINSURANCE_SALVAGE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> NordicReinsuranceSalvageRater::validate(const NordicReinsuranceSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.reinsurance_ref.empty()) problems.emplace_back("reinsurance ref is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double NordicReinsuranceSalvageRater::rateDiscountByClass(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.DISCOUNTBYCLASS", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceSalvageRater::rateDiscountForTerm(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.DISCOUNTFORTERM", 1.10);
    if (in.quantity > 1000000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceSalvageRater::rateSurchargeByClass(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.SURCHARGEBYCLASS", 1.00);
    if (in.deductible_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceSalvageRater::rateSurchargeByAge(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.SURCHARGEBYAGE", 1.25);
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

double NordicReinsuranceSalvageRater::rateCommissionForTerm(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.COMMISSIONFORTERM", 1.00);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceSalvageRater::rateSurchargeForPeril(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.SURCHARGEFORPERIL", 0.95);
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

double NordicReinsuranceSalvageRater::rateCommissionByClass(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.COMMISSIONBYCLASS", 1.10);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceSalvageRater::rateExcessByRoute(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.EXCESSBYROUTE", 0.85);
    if (in.quantity > 50000) {
        amount *= factor * 1.05;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceSalvageRater::rateSurchargeForTerm(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.SURCHARGEFORTERM", 0.85);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceSalvageRater::rateCommissionByAge(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.COMMISSIONBYAGE", 0.95);
    if (in.container_count > 1000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceSalvageRater::rateDiscountForPeril(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.DISCOUNTFORPERIL", 0.85);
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

double NordicReinsuranceSalvageRater::rateExcessByClass(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.EXCESSBYCLASS", 0.85);
    if (in.container_count > 50000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicReinsuranceSalvageRater::rateDiscount(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.DISCOUNT", 1.25);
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

double NordicReinsuranceSalvageRater::rateDiscountByAge(const NordicReinsuranceSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_REINSURANCE_SALVAGE.DISCOUNTBYAGE", 1.25);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
