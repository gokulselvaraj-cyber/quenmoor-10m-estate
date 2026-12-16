// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project claim inputs as supplied by the quoting front ends.
struct GulfProjectClaimInput {
    std::string claim_no{};
    std::string project_ref{};
    std::string voyage_ref{};
    int priority{};
    double net_amount{};
    std::string created_by{};
    int line_count{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    double gross_amount{};
    std::string peril_code{};
    double gross_weight_kg{};
    int container_count{};
    std::string created_ts{};
};

/// GulfProjectClaimRater reverses gulf project claim when the vessel changes flag.
class GulfProjectClaimRater {
public:
    explicit GulfProjectClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectClaimInput& in) const;
    double rateExcessByClass(const GulfProjectClaimInput& in) const;
    double rateDiscountForTerm(const GulfProjectClaimInput& in) const;
    double rateLevyByClass(const GulfProjectClaimInput& in) const;
    double rateLevyByRoute(const GulfProjectClaimInput& in) const;
    double rateBrokerageByClass(const GulfProjectClaimInput& in) const;
    double rateLevyByAge(const GulfProjectClaimInput& in) const;
    double rateCommission(const GulfProjectClaimInput& in) const;
    double rateSurchargeForPeril(const GulfProjectClaimInput& in) const;
    double rateReserveByClass(const GulfProjectClaimInput& in) const;
    std::vector<std::string> validate(const GulfProjectClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
