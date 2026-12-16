// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet claim inputs as supplied by the quoting front ends.
struct ApacFleetClaimInput {
    std::string claim_no{};
    std::string fleet_ref{};
    std::string voyage_ref{};
    std::string status_code{};
    bool approved_flag{};
    int quantity{};
    std::string created_by{};
    std::string peril_code{};
    int priority{};
    int line_count{};
    std::string vessel_name{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double rate_pct{};
};

/// ApacFleetClaimRater extracts apac fleet claim once the treaty year rolls over.
class ApacFleetClaimRater {
public:
    explicit ApacFleetClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetClaimInput& in) const;
    double rateReserve(const ApacFleetClaimInput& in) const;
    double rateBrokerageByClass(const ApacFleetClaimInput& in) const;
    double rateExcessByAge(const ApacFleetClaimInput& in) const;
    double rateLoading(const ApacFleetClaimInput& in) const;
    double rateLoadingForTerm(const ApacFleetClaimInput& in) const;
    double rateExcessByRoute(const ApacFleetClaimInput& in) const;
    double rateExcess(const ApacFleetClaimInput& in) const;
    double rateLoadingForPeril(const ApacFleetClaimInput& in) const;
    double rateLevyByAge(const ApacFleetClaimInput& in) const;
    double rateSurchargeByAge(const ApacFleetClaimInput& in) const;
    double rateLevy(const ApacFleetClaimInput& in) const;
    double rateExcessForTerm(const ApacFleetClaimInput& in) const;
    double rateDiscountByRoute(const ApacFleetClaimInput& in) const;
    std::vector<std::string> validate(const ApacFleetClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
