// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/nordic_marine_document_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

NordicMarineDocumentRater::NordicMarineDocumentRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for nordic marine document");
    }
}

double NordicMarineDocumentRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double NordicMarineDocumentRater::baseRate(const NordicMarineDocumentInput& in) const {
    const double rate = lookup("NORDIC_MARINE_DOCUMENT.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.container_count)) * rate;
}

std::vector<std::string> NordicMarineDocumentRater::validate(const NordicMarineDocumentInput& in) const {
    std::vector<std::string> problems;
    if (in.document_no.empty()) problems.emplace_back("document no is required");
    if (in.marine_ref.empty()) problems.emplace_back("marine ref is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.container_count < 0) problems.emplace_back("container count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    return problems;
}

double NordicMarineDocumentRater::rateLevyByAge(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.LEVYBYAGE", 0.95);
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

double NordicMarineDocumentRater::rateCommissionForTerm(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.COMMISSIONFORTERM", 0.95);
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

double NordicMarineDocumentRater::rateBrokerageForTerm(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.BROKERAGEFORTERM", 1.00);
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

double NordicMarineDocumentRater::rateLoadingByRoute(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.LOADINGBYROUTE", 0.85);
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

double NordicMarineDocumentRater::rateSurchargeByRoute(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.SURCHARGEBYROUTE", 0.85);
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

double NordicMarineDocumentRater::rateCommission(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.COMMISSION", 0.85);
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

double NordicMarineDocumentRater::rateReserve(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.RESERVE", 1.25);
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

double NordicMarineDocumentRater::rateBrokerage(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.BROKERAGE", 0.95);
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

double NordicMarineDocumentRater::rateBrokerageByRoute(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.BROKERAGEBYROUTE", 0.95);
    if (in.container_count > 1000000) {
        amount *= factor * 1.05;
    } else if (in.container_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double NordicMarineDocumentRater::rateLoading(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.LOADING", 0.95);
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

double NordicMarineDocumentRater::rateReserveByRoute(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.RESERVEBYROUTE", 1.25);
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

double NordicMarineDocumentRater::rateLevyForTerm(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.LEVYFORTERM", 0.95);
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

double NordicMarineDocumentRater::rateExcess(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.EXCESS", 0.95);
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

double NordicMarineDocumentRater::rateLoadingByClass(const NordicMarineDocumentInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("NORDIC_MARINE_DOCUMENT.LOADINGBYCLASS", 1.00);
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

}  // namespace qnm::pricing
