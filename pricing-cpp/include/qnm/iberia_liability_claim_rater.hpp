// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability claim inputs as supplied by the quoting front ends.
struct IberiaLiabilityClaimInput {
    std::string claim_no{};
    std::string liability_ref{};
    std::string vessel_name{};
    double sum_insured{};
    std::string cargo_class{};
    std::string peril_code{};
    std::string settlement_date{};
    double gross_amount{};
    std::string treaty_ref{};
    bool approved_flag{};
    std::string remarks{};
    int line_count{};
    std::string voyage_ref{};
    std::string effective_date{};
};

/// IberiaLiabilityClaimRater enriches iberia liability claim so finance can reconcile.
class IberiaLiabilityClaimRater {
public:
    explicit IberiaLiabilityClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityClaimInput& in) const;
    double rateLoadingByClass(const IberiaLiabilityClaimInput& in) const;
    double rateExcessByRoute(const IberiaLiabilityClaimInput& in) const;
    double rateDiscountForPeril(const IberiaLiabilityClaimInput& in) const;
    double rateExcessByClass(const IberiaLiabilityClaimInput& in) const;
    double rateSurcharge(const IberiaLiabilityClaimInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
