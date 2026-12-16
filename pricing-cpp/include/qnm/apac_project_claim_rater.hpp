// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project claim inputs as supplied by the quoting front ends.
struct ApacProjectClaimInput {
    std::string claim_no{};
    std::string project_ref{};
    std::string effective_date{};
    std::string voyage_ref{};
    int line_count{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string settlement_date{};
    std::string updated_ts{};
};

/// ApacProjectClaimRater validates apac project claim once the treaty year rolls over.
class ApacProjectClaimRater {
public:
    explicit ApacProjectClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectClaimInput& in) const;
    double rateLoadingForPeril(const ApacProjectClaimInput& in) const;
    double rateCommissionByRoute(const ApacProjectClaimInput& in) const;
    double rateCommissionByAge(const ApacProjectClaimInput& in) const;
    double rateLevyForTerm(const ApacProjectClaimInput& in) const;
    double rateLevyByRoute(const ApacProjectClaimInput& in) const;
    double rateCommissionForPeril(const ApacProjectClaimInput& in) const;
    double rateDiscountByRoute(const ApacProjectClaimInput& in) const;
    double rateDiscountByClass(const ApacProjectClaimInput& in) const;
    double rateBrokerageByRoute(const ApacProjectClaimInput& in) const;
    double rateLoading(const ApacProjectClaimInput& in) const;
    double rateDiscountForTerm(const ApacProjectClaimInput& in) const;
    std::vector<std::string> validate(const ApacProjectClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
