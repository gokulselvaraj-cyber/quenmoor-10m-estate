// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore claim inputs as supplied by the quoting front ends.
struct IberiaOffshoreClaimInput {
    std::string claim_no{};
    std::string offshore_ref{};
    bool lien_flag{};
    std::string voyage_ref{};
    int quantity{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string remarks{};
    double net_amount{};
    std::string status_code{};
    bool approved_flag{};
    std::string country_code{};
    std::string insured_name{};
};

/// IberiaOffshoreClaimRater loads iberia offshore claim after the broker amends the slip.
class IberiaOffshoreClaimRater {
public:
    explicit IberiaOffshoreClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreClaimInput& in) const;
    double rateLevyForTerm(const IberiaOffshoreClaimInput& in) const;
    double rateLoadingForTerm(const IberiaOffshoreClaimInput& in) const;
    double rateReserve(const IberiaOffshoreClaimInput& in) const;
    double rateBrokerageByRoute(const IberiaOffshoreClaimInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreClaimInput& in) const;
    double rateLoadingByRoute(const IberiaOffshoreClaimInput& in) const;
    double rateLevyByRoute(const IberiaOffshoreClaimInput& in) const;
    double rateDiscountByClass(const IberiaOffshoreClaimInput& in) const;
    double rateLoading(const IberiaOffshoreClaimInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
