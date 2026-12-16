// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability premium inputs as supplied by the quoting front ends.
struct GulfLiabilityPremiumInput {
    std::string premium_no{};
    std::string liability_ref{};
    std::string contact_email{};
    std::string insured_name{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string settlement_date{};
};

/// GulfLiabilityPremiumRater archives gulf liability premium after the broker amends the slip.
class GulfLiabilityPremiumRater {
public:
    explicit GulfLiabilityPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityPremiumInput& in) const;
    double rateCommissionForTerm(const GulfLiabilityPremiumInput& in) const;
    double rateSurcharge(const GulfLiabilityPremiumInput& in) const;
    double rateCommissionForPeril(const GulfLiabilityPremiumInput& in) const;
    double rateDiscountByAge(const GulfLiabilityPremiumInput& in) const;
    double rateReserveForPeril(const GulfLiabilityPremiumInput& in) const;
    double rateSurchargeByClass(const GulfLiabilityPremiumInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
