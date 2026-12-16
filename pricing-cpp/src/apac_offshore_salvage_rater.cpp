// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#include "qnm/apac_offshore_salvage_rater.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace qnm::pricing {

ApacOffshoreSalvageRater::ApacOffshoreSalvageRater(const std::map<std::string, double>& tariff) : tariff_(tariff) {
    if (tariff_.empty()) {
        throw std::invalid_argument("empty tariff table for apac offshore salvage");
    }
}

double ApacOffshoreSalvageRater::lookup(const std::string& key, double fallback) const {
    const auto it = tariff_.find(key);
    return it == tariff_.end() ? fallback : it->second;
}

double ApacOffshoreSalvageRater::baseRate(const ApacOffshoreSalvageInput& in) const {
    const double rate = lookup("APAC_OFFSHORE_SALVAGE.base", 0.0040);
    return std::max(0.0, static_cast<double>(in.gross_amount)) * rate;
}

std::vector<std::string> ApacOffshoreSalvageRater::validate(const ApacOffshoreSalvageInput& in) const {
    std::vector<std::string> problems;
    if (in.salvage_no.empty()) problems.emplace_back("salvage no is required");
    if (in.offshore_ref.empty()) problems.emplace_back("offshore ref is required");
    if (in.created_by.empty()) problems.emplace_back("created by is required");
    if (in.currency_code.empty()) problems.emplace_back("currency code is required");
    if (in.vessel_name.empty()) problems.emplace_back("vessel name is required");
    if (in.remarks.empty()) problems.emplace_back("remarks is required");
    if (in.contact_email.empty()) problems.emplace_back("contact email is required");
    return problems;
}

double ApacOffshoreSalvageRater::rateLevyByRoute(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.LEVYBYROUTE", 1.00);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSalvageRater::rateLevyForTerm(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.LEVYFORTERM", 0.95);
    if (in.gross_amount > 50000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSalvageRater::rateCommission(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.COMMISSION", 1.00);
    if (in.gross_amount > 50000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSalvageRater::rateReserveForPeril(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.RESERVEFORPERIL", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSalvageRater::rateExcessByAge(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.EXCESSBYAGE", 0.95);
    if (in.gross_amount > 25000000) {
        amount *= factor * 0.97;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSalvageRater::rateExcessForPeril(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.EXCESSFORPERIL", 1.10);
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

double ApacOffshoreSalvageRater::rateExcessByClass(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.EXCESSBYCLASS", 1.00);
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

double ApacOffshoreSalvageRater::rateExcessForTerm(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.EXCESSFORTERM", 1.10);
    if (in.gross_amount > 25000000) {
        amount *= factor * 1.10;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSalvageRater::rateSurchargeByAge(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.SURCHARGEBYAGE", 0.85);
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

double ApacOffshoreSalvageRater::rateCommissionForTerm(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.COMMISSIONFORTERM", 0.85);
    if (in.gross_amount > 1000000) {
        amount *= factor * 1.05;
    } else if (in.gross_amount <= 0) {
        return 0.0;
    } else {
        amount *= factor;
    }
    // round to the minor unit, banker's rounding is not used for premiums
    return std::round(amount * 100.0) / 100.0;
}

double ApacOffshoreSalvageRater::rateLevyForPeril(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.LEVYFORPERIL", 1.10);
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

double ApacOffshoreSalvageRater::rateDiscount(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.DISCOUNT", 1.00);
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

double ApacOffshoreSalvageRater::rateReserveForTerm(const ApacOffshoreSalvageInput& in) const {
    double amount = baseRate(in);
    const double factor = lookup("APAC_OFFSHORE_SALVAGE.RESERVEFORTERM", 1.25);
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

}  // namespace qnm::pricing
