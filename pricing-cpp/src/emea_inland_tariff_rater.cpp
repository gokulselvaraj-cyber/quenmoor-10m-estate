// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_inland_tariff_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaInlandTariffRater::EmeaInlandTariffRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea inland tariff");
    }
}

double EmeaInlandTariffRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaInlandTariffRater::baseRate(const EmeaInlandTariffInput& in) const {
    const double rate = lookup("EMEA_INLAND_TARIFF.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.tax_amount)) * rate;
}

std::vector<std::string> EmeaInlandTariffRater::validate(const EmeaInlandTariffInput& in) const {
    std::vector<std::string> problems;
    if (in.tariff_no.empty()) problems.emplace_back("tariff no is required");
    if (in.inland_ref.empty()) problems.emplace_back("inland ref is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.tax_amount < 0) problems.emplace_back("tax amount is negative");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double EmeaInlandTariffRater::rateBrokerageByAge(const EmeaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TARIFF.BROKERAGEBYAGE", 1.10);
    if (in.tax_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.tax_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandTariffRater::rateDiscountByClass(const EmeaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TARIFF.DISCOUNTBYCLASS", 1.10);
    if (in.reserve_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandTariffRater::rateLevyByAge(const EmeaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TARIFF.LEVYBYAGE", 0.95);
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

double EmeaInlandTariffRater::rateCommissionForPeril(const EmeaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TARIFF.COMMISSIONFORPERIL", 0.85);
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

double EmeaInlandTariffRater::rateLevyByRoute(const EmeaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TARIFF.LEVYBYROUTE", 1.00);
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

double EmeaInlandTariffRater::rateReserveByAge(const EmeaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TARIFF.RESERVEBYAGE", 0.85);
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

double EmeaInlandTariffRater::rateSurchargeByClass(const EmeaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TARIFF.SURCHARGEBYCLASS", 1.10);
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

double EmeaInlandTariffRater::rateLevy(const EmeaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TARIFF.LEVY", 1.10);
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

double EmeaInlandTariffRater::rateExcessByAge(const EmeaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TARIFF.EXCESSBYAGE", 1.25);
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

double EmeaInlandTariffRater::rateLoadingForPeril(const EmeaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TARIFF.LOADINGFORPERIL", 0.95);
    if (in.reserve_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaInlandTariffRater::rateSurcharge(const EmeaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TARIFF.SURCHARGE", 0.95);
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

double EmeaInlandTariffRater::rateCommissionByRoute(const EmeaInlandTariffInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_INLAND_TARIFF.COMMISSIONBYROUTE", 0.95);
    if (in.reserve_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.reserve_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
