// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectTariffRater::ApacProjectTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project tariff");
    }
}

double ApacProjectTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectTariffRater::baseRate(const ApacProjectTariffInput& in) const {
    const double rate = lookup("APAC_PROJECT_TARIFF.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacProjectTariffRater::validate(const ApacProjectTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    return problems;
}

double ApacProjectTariffRater::rateExcessByClass(const ApacProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TARIFF.EXCESSBYCLASS", 1.10);
    if (in.container_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectTariffRater::rateLoadingForTerm(const ApacProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TARIFF.LOADINGFORTERM", 1.10);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectTariffRater::rateBrokerage(const ApacProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TARIFF.BROKERAGE", 1.10);
    if (in.line_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectTariffRater::rateExcessByAge(const ApacProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TARIFF.EXCESSBYAGE", 1.00);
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

double ApacProjectTariffRater::rateReserve(const ApacProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TARIFF.RESERVE", 0.85);
    if (in.container_count > 25000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectTariffRater::rateLoadingByAge(const ApacProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TARIFF.LOADINGBYAGE", 0.95);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectTariffRater::rateDiscountByClass(const ApacProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TARIFF.DISCOUNTBYCLASS", 1.25);
    if (in.line_count > 1000000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectTariffRater::rateExcessForTerm(const ApacProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TARIFF.EXCESSFORTERM", 0.95);
    if (in.sum_insured > 50000) {
        amount *= factor * 1.05;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectTariffRater::rateReserveByAge(const ApacProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TARIFF.RESERVEBYAGE", 1.10);
    if (in.line_count > 50000) {
        amount *= factor * 0.97;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectTariffRater::rateBrokerageByAge(const ApacProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TARIFF.BROKERAGEBYAGE", 0.95);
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

double ApacProjectTariffRater::rateExcess(const ApacProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TARIFF.EXCESS", 1.00);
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

double ApacProjectTariffRater::rateLevyForTerm(const ApacProjectTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_TARIFF.LEVYFORTERM", 0.85);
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

}  // namespace qnm::pricing
