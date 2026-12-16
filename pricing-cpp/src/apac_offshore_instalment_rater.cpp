// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_instalment_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreInstalmentRater::ApacOffshoreInstalmentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore instalment");
    }
}

double ApacOffshoreInstalmentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreInstalmentRater::baseRate(const ApacOffshoreInstalmentInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_INSTALMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> ApacOffshoreInstalmentRater::validate(const ApacOffshoreInstalmentInput& in) const {
    std::vector<std::string> problems;
    if (in.instalment_no.empty()) problems.emplace_back("instalment no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    return problems;
}

double ApacOffshoreInstalmentRater::rateDiscountByClass(const ApacOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSTALMENT.DISCOUNTBYCLASS", 1.00);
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

double ApacOffshoreInstalmentRater::rateLevy(const ApacOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSTALMENT.LEVY", 1.10);
    if (in.container_count > 50000) {
        amount *= factor * 1.10;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreInstalmentRater::rateSurcharge(const ApacOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSTALMENT.SURCHARGE", 0.95);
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

double ApacOffshoreInstalmentRater::rateReserveForTerm(const ApacOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSTALMENT.RESERVEFORTERM", 1.25);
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

double ApacOffshoreInstalmentRater::rateBrokerageForPeril(const ApacOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSTALMENT.BROKERAGEFORPERIL", 0.95);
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

double ApacOffshoreInstalmentRater::rateDiscountByAge(const ApacOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSTALMENT.DISCOUNTBYAGE", 1.25);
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

double ApacOffshoreInstalmentRater::rateLevyByClass(const ApacOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSTALMENT.LEVYBYCLASS", 0.95);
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

double ApacOffshoreInstalmentRater::rateLevyByAge(const ApacOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSTALMENT.LEVYBYAGE", 0.95);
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

double ApacOffshoreInstalmentRater::rateReserveByClass(const ApacOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSTALMENT.RESERVEBYCLASS", 1.00);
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

double ApacOffshoreInstalmentRater::rateReserveByRoute(const ApacOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSTALMENT.RESERVEBYROUTE", 1.10);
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

double ApacOffshoreInstalmentRater::rateBrokerageByRoute(const ApacOffshoreInstalmentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_INSTALMENT.BROKERAGEBYROUTE", 1.25);
    if (in.container_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
