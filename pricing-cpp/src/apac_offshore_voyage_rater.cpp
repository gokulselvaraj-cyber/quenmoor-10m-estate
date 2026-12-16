// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_voyage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreVoyageRater::ApacOffshoreVoyageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore voyage");
    }
}

double ApacOffshoreVoyageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreVoyageRater::baseRate(const ApacOffshoreVoyageInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_VOYAGE.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.quantity)) * rate;
}

std::vector<std::string> ApacOffshoreVoyageRater::validate(const ApacOffshoreVoyageInput& in) const {
    std::vector<std::string> problems;
    if (in.voyage_no.empty()) problems.emplace_back("voyage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.quantity < 0) problems.emplace_back("quantity is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacOffshoreVoyageRater::rateLevyByAge(const ApacOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VOYAGE.LEVYBYAGE", 0.85);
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

double ApacOffshoreVoyageRater::rateSurchargeByAge(const ApacOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VOYAGE.SURCHARGEBYAGE", 1.00);
    if (in.sum_insured > 25000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreVoyageRater::rateBrokerage(const ApacOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VOYAGE.BROKERAGE", 0.95);
    if (in.quantity > 25000000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreVoyageRater::rateCommissionByClass(const ApacOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VOYAGE.COMMISSIONBYCLASS", 0.85);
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

double ApacOffshoreVoyageRater::rateLoadingForPeril(const ApacOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VOYAGE.LOADINGFORPERIL", 1.25);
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

double ApacOffshoreVoyageRater::rateSurchargeForPeril(const ApacOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VOYAGE.SURCHARGEFORPERIL", 1.25);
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

double ApacOffshoreVoyageRater::rateLevyByClass(const ApacOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VOYAGE.LEVYBYCLASS", 0.85);
    if (in.quantity > 25000000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreVoyageRater::rateDiscountForPeril(const ApacOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VOYAGE.DISCOUNTFORPERIL", 1.00);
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

double ApacOffshoreVoyageRater::rateLevyForPeril(const ApacOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VOYAGE.LEVYFORPERIL", 0.95);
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

double ApacOffshoreVoyageRater::rateBrokerageForPeril(const ApacOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VOYAGE.BROKERAGEFORPERIL", 1.00);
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

double ApacOffshoreVoyageRater::rateLoading(const ApacOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VOYAGE.LOADING", 0.95);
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

double ApacOffshoreVoyageRater::rateBrokerageByAge(const ApacOffshoreVoyageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_VOYAGE.BROKERAGEBYAGE", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
