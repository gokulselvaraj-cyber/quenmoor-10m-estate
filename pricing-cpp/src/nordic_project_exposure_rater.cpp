// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_project_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicProjectExposureRater::NordicProjectExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic project exposure");
    }
}

double NordicProjectExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicProjectExposureRater::baseRate(const NordicProjectExposureInput& in) const {
    const double rate = lookup("NORDIC_PROJECT_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> NordicProjectExposureRater::validate(const NordicProjectExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.broker_ref.empty()) problems.emplace_back("broker ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.rate_pct < 0) problems.emplace_back("rate pct is negative");
    return problems;
}

double NordicProjectExposureRater::rateSurchargeForPeril(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.SURCHARGEFORPERIL", 1.10);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExposureRater::rateLevyByRoute(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.LEVYBYROUTE", 0.95);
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

double NordicProjectExposureRater::rateExcessByAge(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.EXCESSBYAGE", 0.85);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExposureRater::rateSurcharge(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.SURCHARGE", 1.00);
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

double NordicProjectExposureRater::rateReserveByRoute(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.RESERVEBYROUTE", 1.10);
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

double NordicProjectExposureRater::rateLoadingByClass(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.LOADINGBYCLASS", 0.85);
    if (in.rate_pct > 50000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExposureRater::rateDiscount(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.DISCOUNT", 1.00);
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

double NordicProjectExposureRater::rateBrokerage(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.BROKERAGE", 0.95);
    if (in.gross_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExposureRater::rateLoadingForTerm(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.LOADINGFORTERM", 1.10);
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

double NordicProjectExposureRater::rateBrokerageForPeril(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.BROKERAGEFORPERIL", 0.95);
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

double NordicProjectExposureRater::rateReserveByClass(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.RESERVEBYCLASS", 0.95);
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

double NordicProjectExposureRater::rateLoadingByAge(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.LOADINGBYAGE", 0.95);
    if (in.rate_pct > 1000) {
        amount *= factor * 1.10;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExposureRater::rateLoadingByRoute(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.LOADINGBYROUTE", 0.85);
    if (in.rate_pct > 1000000) {
        amount *= factor * 1.05;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicProjectExposureRater::rateCommissionForPeril(const NordicProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_PROJECT_EXPOSURE.COMMISSIONFORPERIL", 1.10);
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

}  // namespace qnm::pricing
