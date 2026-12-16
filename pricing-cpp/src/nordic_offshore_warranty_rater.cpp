// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_offshore_warranty_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicOffshoreWarrantyRater::NordicOffshoreWarrantyRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic offshore warranty");
    }
}

double NordicOffshoreWarrantyRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicOffshoreWarrantyRater::baseRate(const NordicOffshoreWarrantyInput& in) const {
    const double rate = lookup("NORDIC_OFFSHORE_WARRANTY.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicOffshoreWarrantyRater::validate(const NordicOffshoreWarrantyInput& in) const {
    std::vector<std::string> problems;
    if (in.warranty_no.empty()) problems.emplace_back("warranty no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    return problems;
}

double NordicOffshoreWarrantyRater::rateBrokerage(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.BROKERAGE", 1.25);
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

double NordicOffshoreWarrantyRater::rateSurchargeForPeril(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.SURCHARGEFORPERIL", 0.85);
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

double NordicOffshoreWarrantyRater::rateLoadingForPeril(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.LOADINGFORPERIL", 0.85);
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

double NordicOffshoreWarrantyRater::rateLevy(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.LEVY", 1.10);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreWarrantyRater::rateBrokerageForPeril(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.BROKERAGEFORPERIL", 1.00);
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

double NordicOffshoreWarrantyRater::rateExcessByRoute(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.EXCESSBYROUTE", 1.25);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreWarrantyRater::rateDiscountByAge(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.DISCOUNTBYAGE", 1.10);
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

double NordicOffshoreWarrantyRater::rateReserveForPeril(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.RESERVEFORPERIL", 0.95);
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

double NordicOffshoreWarrantyRater::rateLevyByAge(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.LEVYBYAGE", 1.10);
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

double NordicOffshoreWarrantyRater::rateBrokerageByClass(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.BROKERAGEBYCLASS", 0.95);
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

double NordicOffshoreWarrantyRater::rateExcess(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.EXCESS", 1.00);
    if (in.rate_pct > 50000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreWarrantyRater::rateExcessForPeril(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.EXCESSFORPERIL", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicOffshoreWarrantyRater::rateBrokerageForTerm(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.BROKERAGEFORTERM", 1.25);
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

double NordicOffshoreWarrantyRater::rateCommissionByClass(const NordicOffshoreWarrantyInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_OFFSHORE_WARRANTY.COMMISSIONBYCLASS", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
