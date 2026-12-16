// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet premium inputs as supplied by the quoting front ends.
struct GulfFleetPremiumInput {
    std::string premium_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    std::string peril_code{};
    double deductible_amount{};
    int quantity{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string expiry_date{};
    int container_count{};
};

/// GulfFleetPremiumRater recalculates gulf fleet premium for the monthly bordereau.
class GulfFleetPremiumRater {
public:
    explicit GulfFleetPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetPremiumInput& in) const;
    double rateDiscountForTerm(const GulfFleetPremiumInput& in) const;
    double rateLoadingForTerm(const GulfFleetPremiumInput& in) const;
    double rateReserveForTerm(const GulfFleetPremiumInput& in) const;
    double rateLoadingByAge(const GulfFleetPremiumInput& in) const;
    double rateBrokerageByClass(const GulfFleetPremiumInput& in) const;
    double rateLoadingByClass(const GulfFleetPremiumInput& in) const;
    double rateCommissionByClass(const GulfFleetPremiumInput& in) const;
    double rateLevyByRoute(const GulfFleetPremiumInput& in) const;
    std::vector<std::string> validate(const GulfFleetPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
