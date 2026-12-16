// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/emea_storage_referral_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

EmeaStorageReferralRater::EmeaStorageReferralRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for emea storage referral");
    }
}

double EmeaStorageReferralRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double EmeaStorageReferralRater::baseRate(const EmeaStorageReferralInput& in) const {
    const double rate = lookup("EMEA_STORAGE_REFERRAL.base", 0.0075);
    return std::max(0.0, static_cast<double>(in.sum_insured)) * rate;
}

std::vector<std::string> EmeaStorageReferralRater::validate(const EmeaStorageReferralInput& in) const {
    std::vector<std::string> problems;
    if (in.referral_no.empty()) problems.emplace_back("referral no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.port_of_discharge.empty()) problems.emplace_back("port of discharge is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.treaty_ref.empty()) problems.emplace_back("treaty ref is required");
    if (in.sum_insured < 0) problems.emplace_back("sum insured is negative");
    return problems;
}

double EmeaStorageReferralRater::rateCommissionByClass(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.COMMISSIONBYCLASS", 1.25);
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

double EmeaStorageReferralRater::rateLoadingByClass(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.LOADINGBYCLASS", 1.25);
    if (in.priority > 50000) {
        amount *= factor * 0.97;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReferralRater::rateLevyByRoute(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.LEVYBYROUTE", 1.25);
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

double EmeaStorageReferralRater::rateBrokerageByClass(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.BROKERAGEBYCLASS", 1.25);
    if (in.priority > 25000000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReferralRater::rateSurcharge(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.SURCHARGE", 1.00);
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

double EmeaStorageReferralRater::rateSurchargeForPeril(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.SURCHARGEFORPERIL", 0.95);
    if (in.priority > 50000) {
        amount *= factor * 1.05;
    } else if (in.priority <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReferralRater::rateExcess(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.EXCESS", 0.85);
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

double EmeaStorageReferralRater::rateSurchargeByRoute(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.SURCHARGEBYROUTE", 0.85);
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

double EmeaStorageReferralRater::rateLevy(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.LEVY", 1.00);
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

double EmeaStorageReferralRater::rateLevyByAge(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.LEVYBYAGE", 1.25);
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

double EmeaStorageReferralRater::rateBrokerageByRoute(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.BROKERAGEBYROUTE", 0.85);
    if (in.deductible_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.deductible_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double EmeaStorageReferralRater::rateCommissionByRoute(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.COMMISSIONBYROUTE", 0.85);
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

double EmeaStorageReferralRater::rateDiscountByRoute(const EmeaStorageReferralInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("EMEA_STORAGE_REFERRAL.DISCOUNTBYROUTE", 1.00);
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

}  // namespace qnm::pricing
