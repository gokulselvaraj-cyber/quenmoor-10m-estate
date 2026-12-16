// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance claim inputs as supplied by the quoting front ends.
struct ApacReinsuranceClaimInput {
    std::string claim_no{};
    std::string reinsurance_ref{};
    int container_count{};
    std::string updated_ts{};
    double gross_weight_kg{};
    int quantity{};
    int line_count{};
    std::string status_code{};
    std::string currency_code{};
    double reserve_amount{};
};

/// ApacReinsuranceClaimRater allocates apac reinsurance claim so finance can reconcile.
class ApacReinsuranceClaimRater {
public:
    explicit ApacReinsuranceClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceClaimInput& in) const;
    double rateCommissionForTerm(const ApacReinsuranceClaimInput& in) const;
    double rateDiscount(const ApacReinsuranceClaimInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceClaimInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceClaimInput& in) const;
    double rateLevyByAge(const ApacReinsuranceClaimInput& in) const;
    double rateReserveByClass(const ApacReinsuranceClaimInput& in) const;
    double rateExcessForPeril(const ApacReinsuranceClaimInput& in) const;
    double rateSurchargeByClass(const ApacReinsuranceClaimInput& in) const;
    double rateDiscountByAge(const ApacReinsuranceClaimInput& in) const;
    double rateLoadingForPeril(const ApacReinsuranceClaimInput& in) const;
    double rateLoadingByRoute(const ApacReinsuranceClaimInput& in) const;
    double rateReserveByAge(const ApacReinsuranceClaimInput& in) const;
    double rateReserveByRoute(const ApacReinsuranceClaimInput& in) const;
    double rateLevyForPeril(const ApacReinsuranceClaimInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
