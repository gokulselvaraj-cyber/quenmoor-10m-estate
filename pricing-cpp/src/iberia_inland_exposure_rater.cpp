// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/iberia_inland_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

IberiaInlandExposureRater::IberiaInlandExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for iberia inland exposure");
    }
}

double IberiaInlandExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double IberiaInlandExposureRater::baseRate(const IberiaInlandExposureInput& in) const {
    const double rate = lookup("IBERIA_INLAND_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.deductible_amount)) * rate;
}

std::vector<std::string> IberiaInlandExposureRater::validate(const IberiaInlandExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.deductible_amount < 0) problems.emplace_back("deductible amount is negative");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.insured_name.empty()) problems.emplace_back("insured name is required");
    return problems;
}

double IberiaInlandExposureRater::rateCommissionByRoute(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.COMMISSIONBYROUTE", 0.95);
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

double IberiaInlandExposureRater::rateDiscountByClass(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.DISCOUNTBYCLASS", 0.85);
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

double IberiaInlandExposureRater::rateLoadingByRoute(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.LOADINGBYROUTE", 0.85);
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

double IberiaInlandExposureRater::rateReserveForPeril(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.RESERVEFORPERIL", 1.10);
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

double IberiaInlandExposureRater::rateLevyForPeril(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.LEVYFORPERIL", 0.95);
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

double IberiaInlandExposureRater::rateCommission(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.COMMISSION", 1.00);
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

double IberiaInlandExposureRater::rateLevyForTerm(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.LEVYFORTERM", 1.10);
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

double IberiaInlandExposureRater::rateExcessByAge(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.EXCESSBYAGE", 1.00);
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

double IberiaInlandExposureRater::rateBrokerage(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.BROKERAGE", 1.25);
    if (in.sum_insured > 1000000) {
        amount *= factor * 1.10;
    } else if (in.sum_insured <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double IberiaInlandExposureRater::rateBrokerageByAge(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.BROKERAGEBYAGE", 0.95);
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

double IberiaInlandExposureRater::rateLevyByRoute(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.LEVYBYROUTE", 1.25);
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

double IberiaInlandExposureRater::rateLoadingForPeril(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.LOADINGFORPERIL", 0.85);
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

double IberiaInlandExposureRater::rateCommissionByAge(const IberiaInlandExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("IBERIA_INLAND_EXPOSURE.COMMISSIONBYAGE", 1.00);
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

}  // namespace qnm::pricing
