// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_retrocession_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageRetrocessionRater::EmeaStorageRetrocessionRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage retrocession");
    }
}

double EmeaStorageRetrocessionRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageRetrocessionRater::baseRate(const EmeaStorageRetrocessionInput& in) const {
    const double rate = lookup("EMEA_STORAGE_RETROCESSION.base", 0.0210);
    return std::max(0.0, static_cast<double>(in.exposure_amount)) * rate;
}

std::vector<std::string> EmeaStorageRetrocessionRater::validate(const EmeaStorageRetrocessionInput& in) const {
    std::vector<std::string> problems;
    if (in.retrocession_no.empty()) problems.emplace_back("retrocession no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.status_code.empty()) problems.emplace_back("status code is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.surveyor_ref.empty()) problems.emplace_back("surveyor ref is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double EmeaStorageRetrocessionRater::rateBrokerage(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.BROKERAGE", 0.85);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateReserveForPeril(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.RESERVEFORPERIL", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateCommission(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.COMMISSION", 1.10);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateCommissionForTerm(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.COMMISSIONFORTERM", 0.95);
    if (in.exposure_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateDiscount(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.DISCOUNT", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateCommissionByClass(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.COMMISSIONBYCLASS", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateSurchargeForPeril(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.SURCHARGEFORPERIL", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateSurchargeForTerm(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.SURCHARGEFORTERM", 0.85);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateReserve(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.RESERVE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateLevyByClass(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.LEVYBYCLASS", 0.85);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.10;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateBrokerageForTerm(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.BROKERAGEFORTERM", 1.10);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateLoadingByRoute(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.LOADINGBYROUTE", 0.95);
    if (in.exposure_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateBrokerageByRoute(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.BROKERAGEBYROUTE", 1.00);
    if (in.exposure_amount > 1000) {
        amount *= factor * 1.05;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageRetrocessionRater::rateDiscountByRoute(const EmeaStorageRetrocessionInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_RETROCESSION.DISCOUNTBYROUTE", 0.95);
    if (in.exposure_amount > 1000) {
        amount *= factor * 0.97;
    } else if (in.exposure_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
