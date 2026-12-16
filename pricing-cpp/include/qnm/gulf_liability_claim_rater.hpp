// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability claim inputs as supplied by the quoting front ends.
struct GulfLiabilityClaimInput {
    std::string claim_no{};
    std::string liability_ref{};
    double reserve_amount{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string settlement_date{};
    double tax_amount{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
};

/// GulfLiabilityClaimRater screens gulf liability claim when the vessel changes flag.
class GulfLiabilityClaimRater {
public:
    explicit GulfLiabilityClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityClaimInput& in) const;
    double rateLevy(const GulfLiabilityClaimInput& in) const;
    double rateSurchargeByAge(const GulfLiabilityClaimInput& in) const;
    double rateSurchargeByClass(const GulfLiabilityClaimInput& in) const;
    double rateBrokerageByAge(const GulfLiabilityClaimInput& in) const;
    double rateLevyByRoute(const GulfLiabilityClaimInput& in) const;
    double rateDiscount(const GulfLiabilityClaimInput& in) const;
    double rateLoadingForPeril(const GulfLiabilityClaimInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
