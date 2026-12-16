// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_transit_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaTransitWarrantyRater::IberiaTransitWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia transit warranty");
    }
}

double IberiaTransitWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaTransitWarrantyRater::baseRate(const IberiaTransitWarrantyInput& in) const {
    const double rate = lookup("IBERIA_TRANSIT_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaTransitWarrantyRater::validate(const IberiaTransitWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.transit_ref.empty()) problems.emplace_back("transit ref is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.priority < 0) problems.emplace_back("priority is negative");
    return problems;
}

double IberiaTransitWarrantyRater::rateReserveForPeril(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.RESERVEFORPERIL", 0.85);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitWarrantyRater::rateExcessByRoute(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.EXCESSBYROUTE", 0.95);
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

double IberiaTransitWarrantyRater::rateDiscountForPeril(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.DISCOUNTFORPERIL", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitWarrantyRater::rateBrokerageByAge(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.BROKERAGEBYAGE", 1.00);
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

double IberiaTransitWarrantyRater::rateLoading(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.LOADING", 0.95);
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

double IberiaTransitWarrantyRater::rateDiscountByClass(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.DISCOUNTBYCLASS", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitWarrantyRater::rateLoadingByAge(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.LOADINGBYAGE", 1.25);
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

double IberiaTransitWarrantyRater::rateCommissionByRoute(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.COMMISSIONBYROUTE", 1.25);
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

double IberiaTransitWarrantyRater::rateBrokerageForPeril(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.BROKERAGEFORPERIL", 1.10);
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

double IberiaTransitWarrantyRater::rateCommissionForPeril(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.COMMISSIONFORPERIL", 1.25);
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

double IberiaTransitWarrantyRater::rateDiscount(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.DISCOUNT", 1.00);
    if (in.priority > 25000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaTransitWarrantyRater::rateLevyByRoute(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.LEVYBYROUTE", 1.10);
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

double IberiaTransitWarrantyRater::rateBrokerageByRoute(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.BROKERAGEBYROUTE", 1.00);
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

double IberiaTransitWarrantyRater::rateLevyByAge(const IberiaTransitWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_TRANSIT_WARRANTY.LEVYBYAGE", 1.10);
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

}  // namespace qnm::pricing
