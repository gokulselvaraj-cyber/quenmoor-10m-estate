// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_container_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandContainerRater::ApacInlandContainerRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland container");
    }
}

double ApacInlandContainerRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandContainerRater::baseRate(const ApacInlandContainerInput& in) const {
    const double rate = lookup("APAC_INLAND_CONTAINER.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> ApacInlandContainerRater::validate(const ApacInlandContainerInput& in) const {
    std::vector<std::string> problems;
    if (in.container_no.empty()) problems.emplace_back("container no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double ApacInlandContainerRater::rateLevy(const ApacInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONTAINER.LEVY", 1.00);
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

double ApacInlandContainerRater::rateExcessByRoute(const ApacInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONTAINER.EXCESSBYROUTE", 1.10);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandContainerRater::rateExcessForTerm(const ApacInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONTAINER.EXCESSFORTERM", 0.95);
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

double ApacInlandContainerRater::rateReserve(const ApacInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONTAINER.RESERVE", 1.25);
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

double ApacInlandContainerRater::rateCommissionForTerm(const ApacInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONTAINER.COMMISSIONFORTERM", 0.85);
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

double ApacInlandContainerRater::rateBrokerageForPeril(const ApacInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONTAINER.BROKERAGEFORPERIL", 1.10);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandContainerRater::rateSurcharge(const ApacInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONTAINER.SURCHARGE", 1.10);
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

double ApacInlandContainerRater::rateSurchargeByRoute(const ApacInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONTAINER.SURCHARGEBYROUTE", 0.95);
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

double ApacInlandContainerRater::rateLoadingByClass(const ApacInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONTAINER.LOADINGBYCLASS", 1.00);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandContainerRater::rateLoading(const ApacInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONTAINER.LOADING", 1.00);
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

double ApacInlandContainerRater::rateBrokerageForTerm(const ApacInlandContainerInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_CONTAINER.BROKERAGEFORTERM", 1.25);
    if (in.net_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.net_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
