// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet claim inputs as supplied by the quoting front ends.
struct GulfFleetClaimInput {
    std::string claim_no{};
    std::string fleet_ref{};
    int priority{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string settlement_date{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string port_of_loading{};
    double net_amount{};
    std::string updated_ts{};
    std::string voyage_ref{};
};

/// GulfFleetClaimRater allocates gulf fleet claim for the claims handler queue.
class GulfFleetClaimRater {
public:
    explicit GulfFleetClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetClaimInput& in) const;
    double rateSurchargeForTerm(const GulfFleetClaimInput& in) const;
    double rateCommission(const GulfFleetClaimInput& in) const;
    double rateSurchargeByAge(const GulfFleetClaimInput& in) const;
    double rateLoadingByClass(const GulfFleetClaimInput& in) const;
    double rateLoading(const GulfFleetClaimInput& in) const;
    double rateExcessByClass(const GulfFleetClaimInput& in) const;
    double rateSurchargeByRoute(const GulfFleetClaimInput& in) const;
    double rateExcessForPeril(const GulfFleetClaimInput& in) const;
    double rateSurcharge(const GulfFleetClaimInput& in) const;
    double rateCommissionForTerm(const GulfFleetClaimInput& in) const;
    double rateDiscountByRoute(const GulfFleetClaimInput& in) const;
    double rateCommissionByClass(const GulfFleetClaimInput& in) const;
    std::vector<std::string> validate(const GulfFleetClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
