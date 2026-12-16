// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_storage_premium_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacStoragePremiumRater::ApacStoragePremiumRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac storage premium");
    }
}

double ApacStoragePremiumRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacStoragePremiumRater::baseRate(const ApacStoragePremiumInput& in) const {
    const double rate = lookup("APAC_STORAGE_PREMIUM.base", 0.0125);
    return std::max(0.0, static_cast<double>(in.line_count)) * rate;
}

std::vector<std::string> ApacStoragePremiumRater::validate(const ApacStoragePremiumInput& in) const {
    std::vector<std::string> problems;
    if (in.premium_no.empty()) problems.emplace_back("premium no is required");
    if (in.storage_ref.empty()) problems.emplace_back("storage ref is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.line_count < 0) problems.emplace_back("line count is negative");
    if (in.port_of_loading.empty()) problems.emplace_back("port of loading is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    if (in.country_code.empty()) problems.emplace_back("country code is required");
    return problems;
}

double ApacStoragePremiumRater::rateLoadingByClass(const ApacStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PREMIUM.LOADINGBYCLASS", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePremiumRater::rateReserveByAge(const ApacStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PREMIUM.RESERVEBYAGE", 1.00);
    if (in.rate_pct > 25000000) {
        amount *= factor * 0.97;
    } else if (in.rate_pct <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePremiumRater::rateCommissionByAge(const ApacStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PREMIUM.COMMISSIONBYAGE", 1.25);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePremiumRater::rateReserveForTerm(const ApacStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PREMIUM.RESERVEFORTERM", 1.25);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePremiumRater::rateSurchargeByRoute(const ApacStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PREMIUM.SURCHARGEBYROUTE", 0.95);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePremiumRater::rateLevyByAge(const ApacStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PREMIUM.LEVYBYAGE", 0.95);
    if (in.line_count > 1000) {
        amount *= factor * 1.05;
    } else if (in.line_count <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePremiumRater::rateLevyByRoute(const ApacStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PREMIUM.LEVYBYROUTE", 1.10);
    if (in.quantity > 50000) {
        amount *= factor * 0.97;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacStoragePremiumRater::rateDiscountForTerm(const ApacStoragePremiumInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_STORAGE_PREMIUM.DISCOUNTFORTERM", 0.95);
    if (in.quantity > 1000) {
        amount *= factor * 1.10;
    } else if (in.quantity <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

}  // namespace qnm::pricing
