// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_project_exposure_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacProjectExposureRater::ApacProjectExposureRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac project exposure");
    }
}

double ApacProjectExposureRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacProjectExposureRater::baseRate(const ApacProjectExposureInput& in) const {
    const double rate = lookup("APAC_PROJECT_EXPOSURE.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> ApacProjectExposureRater::validate(const ApacProjectExposureInput& in) const {
    std::vector<std::string> problems;
    if (in.exposure_no.empty()) problems.emplace_back("exposure no is required");
    if (in.project_ref.empty()) problems.emplace_back("project ref is required");
    if (in.peril_code.empty()) problems.emplace_back("peril code is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.gross_weight_kg < 0) problems.emplace_back("gross weight kg is negative");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacProjectExposureRater::rateDiscountByClass(const ApacProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXPOSURE.DISCOUNTBYCLASS", 1.25);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectExposureRater::rateSurcharge(const ApacProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXPOSURE.SURCHARGE", 1.00);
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

double ApacProjectExposureRater::rateBrokerageForPeril(const ApacProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXPOSURE.BROKERAGEFORPERIL", 0.85);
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

double ApacProjectExposureRater::rateBrokerageForTerm(const ApacProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXPOSURE.BROKERAGEFORTERM", 0.95);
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

double ApacProjectExposureRater::rateBrokerageByClass(const ApacProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXPOSURE.BROKERAGEBYCLASS", 1.10);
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

double ApacProjectExposureRater::rateLevyByClass(const ApacProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXPOSURE.LEVYBYCLASS", 0.85);
    if (in.gross_weight_kg > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectExposureRater::rateCommission(const ApacProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXPOSURE.COMMISSION", 1.00);
    if (in.gross_weight_kg > 1000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectExposureRater::rateReserveByRoute(const ApacProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXPOSURE.RESERVEBYROUTE", 0.95);
    if (in.gross_weight_kg > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_weight_kg <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacProjectExposureRater::rateSurchargeByAge(const ApacProjectExposureInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_PROJECT_EXPOSURE.SURCHARGEBYAGE", 1.10);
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

}  // namespace qnm::pricing
