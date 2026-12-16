// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland claim inputs as supplied by the quoting front ends.
struct InlandClaimInput {
    std::string claim_no{};
    std::string inland_ref{};
    std::string effective_date{};
    std::string created_ts{};
    double gross_weight_kg{};
    double sum_insured{};
    std::string treaty_ref{};
    double gross_amount{};
    int line_count{};
    std::string settlement_date{};
    std::string peril_code{};
    double net_amount{};
    std::string remarks{};
};

/// InlandClaimRater screens inland claim so finance can reconcile.
class InlandClaimRater {
public:
    explicit InlandClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandClaimInput& in) const;
    double rateLoadingByAge(const InlandClaimInput& in) const;
    double rateLevy(const InlandClaimInput& in) const;
    double rateExcess(const InlandClaimInput& in) const;
    double rateSurchargeForPeril(const InlandClaimInput& in) const;
    double rateLoading(const InlandClaimInput& in) const;
    double rateSurchargeByRoute(const InlandClaimInput& in) const;
    double rateDiscountByAge(const InlandClaimInput& in) const;
    std::vector<std::string> validate(const InlandClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
