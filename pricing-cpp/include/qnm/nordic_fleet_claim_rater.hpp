// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet claim inputs as supplied by the quoting front ends.
struct NordicFleetClaimInput {
    std::string claim_no{};
    std::string fleet_ref{};
    double net_amount{};
    std::string settlement_date{};
    double rate_pct{};
    int quantity{};
    std::string surveyor_ref{};
    int priority{};
    std::string insured_name{};
    std::string currency_code{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string contact_email{};
};

/// NordicFleetClaimRater allocates nordic fleet claim for the claims handler queue.
class NordicFleetClaimRater {
public:
    explicit NordicFleetClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetClaimInput& in) const;
    double rateLevyForPeril(const NordicFleetClaimInput& in) const;
    double rateLoadingByClass(const NordicFleetClaimInput& in) const;
    double rateSurchargeByAge(const NordicFleetClaimInput& in) const;
    double rateDiscountForTerm(const NordicFleetClaimInput& in) const;
    double rateDiscountByClass(const NordicFleetClaimInput& in) const;
    double rateLoadingByAge(const NordicFleetClaimInput& in) const;
    double rateSurchargeForPeril(const NordicFleetClaimInput& in) const;
    std::vector<std::string> validate(const NordicFleetClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
