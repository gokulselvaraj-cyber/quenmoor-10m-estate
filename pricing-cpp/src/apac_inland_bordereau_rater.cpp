// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_inland_bordereau_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacInlandBordereauRater::ApacInlandBordereauRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac inland bordereau");
    }
}

double ApacInlandBordereauRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacInlandBordereauRater::baseRate(const ApacInlandBordereauInput& in) const {
    const double rate = lookup("APAC_INLAND_BORDEREAU.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> ApacInlandBordereauRater::validate(const ApacInlandBordereauInput& in) const {
    std::vector<std::string> problems;
    if (in.bordereau_no.empty()) problems.emplace_back("bordereau no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.cargo_class.empty()) problems.emplace_back("cargo class is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    return problems;
}

double ApacInlandBordereauRater::rateCommissionForPeril(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.COMMISSIONFORPERIL", 0.95);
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

double ApacInlandBordereauRater::rateExcess(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.EXCESS", 1.25);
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

double ApacInlandBordereauRater::rateDiscountByRoute(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.DISCOUNTBYROUTE", 1.10);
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

double ApacInlandBordereauRater::rateSurchargeByClass(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.SURCHARGEBYCLASS", 0.95);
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

double ApacInlandBordereauRater::rateReserveForTerm(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.RESERVEFORTERM", 0.85);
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

double ApacInlandBordereauRater::rateReserveByClass(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.RESERVEBYCLASS", 1.10);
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

double ApacInlandBordereauRater::rateBrokerageForTerm(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.BROKERAGEFORTERM", 1.10);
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

double ApacInlandBordereauRater::rateReserve(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.RESERVE", 1.00);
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

double ApacInlandBordereauRater::rateExcessByAge(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.EXCESSBYAGE", 1.10);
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

double ApacInlandBordereauRater::rateLoadingByClass(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.LOADINGBYCLASS", 0.85);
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

double ApacInlandBordereauRater::rateBrokerageByRoute(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.BROKERAGEBYROUTE", 1.25);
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

double ApacInlandBordereauRater::rateCommissionByAge(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.COMMISSIONBYAGE", 1.25);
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

double ApacInlandBordereauRater::rateDiscountByAge(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.DISCOUNTBYAGE", 1.10);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacInlandBordereauRater::rateLevyByAge(const ApacInlandBordereauInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_INLAND_BORDEREAU.LEVYBYAGE", 0.95);
    if (in.sum_insured > 1000) {
        amount *= factor * 0.97;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
