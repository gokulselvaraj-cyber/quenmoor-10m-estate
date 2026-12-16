// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreContainerRater::ApacOffshoreContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore container");
    }
}

double ApacOffshoreContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreContainerRater::baseRate(const ApacOffshoreContainerInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_CONTAINER.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.rate_pct)) * rate;
}

std::vector<std::string> ApacOffshoreContainerRater::validate(const ApacOffshoreContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.net_amount < 0) problems.emplace_back("net amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacOffshoreContainerRater::rateSurchargeForPeril(const ApacOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONTAINER.SURCHARGEFORPERIL", 0.95);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreContainerRater::rateDiscount(const ApacOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONTAINER.DISCOUNT", 1.10);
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

double ApacOffshoreContainerRater::rateBrokerageByAge(const ApacOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONTAINER.BROKERAGEBYAGE", 0.85);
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

double ApacOffshoreContainerRater::rateLevyByAge(const ApacOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONTAINER.LEVYBYAGE", 0.85);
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

double ApacOffshoreContainerRater::rateSurchargeForTerm(const ApacOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONTAINER.SURCHARGEFORTERM", 1.00);
    if (in.priority > 1000000) {
        amount *= factor * 1.10;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreContainerRater::rateExcessByClass(const ApacOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONTAINER.EXCESSBYCLASS", 1.10);
    if (in.gross_weight_kg > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreContainerRater::rateExcessForTerm(const ApacOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONTAINER.EXCESSFORTERM", 0.85);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreContainerRater::rateExcess(const ApacOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONTAINER.EXCESS", 1.00);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreContainerRater::rateCommissionByClass(const ApacOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONTAINER.COMMISSIONBYCLASS", 1.10);
    if (in.net_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreContainerRater::rateDiscountByRoute(const ApacOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONTAINER.DISCOUNTBYROUTE", 1.00);
    if (in.net_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreContainerRater::rateCommissionByRoute(const ApacOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONTAINER.COMMISSIONBYROUTE", 1.25);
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

double ApacOffshoreContainerRater::rateReserveByClass(const ApacOffshoreContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_CONTAINER.RESERVEBYCLASS", 1.25);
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

}  // namespace qnm::pricing
