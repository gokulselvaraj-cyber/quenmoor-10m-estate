// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland claim inputs as supplied by the quoting front ends.
struct IberiaInlandClaimInput {
    std::string claim_no{};
    std::string inland_ref{};
    std::string status_code{};
    std::string vessel_name{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    double rate_pct{};
    int line_count{};
    std::string surveyor_ref{};
    std::string effective_date{};
    bool approved_flag{};
    std::string created_ts{};
};

/// IberiaInlandClaimRater loads iberia inland claim when the vessel changes flag.
class IberiaInlandClaimRater {
public:
    explicit IberiaInlandClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandClaimInput& in) const;
    double rateLevyForTerm(const IberiaInlandClaimInput& in) const;
    double rateExcessForPeril(const IberiaInlandClaimInput& in) const;
    double rateReserveForTerm(const IberiaInlandClaimInput& in) const;
    double rateCommissionForTerm(const IberiaInlandClaimInput& in) const;
    double rateSurchargeByAge(const IberiaInlandClaimInput& in) const;
    double rateDiscountByRoute(const IberiaInlandClaimInput& in) const;
    double rateExcessByAge(const IberiaInlandClaimInput& in) const;
    double rateLoading(const IberiaInlandClaimInput& in) const;
    double rateBrokerage(const IberiaInlandClaimInput& in) const;
    double rateBrokerageByClass(const IberiaInlandClaimInput& in) const;
    std::vector<std::string> validate(const IberiaInlandClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
