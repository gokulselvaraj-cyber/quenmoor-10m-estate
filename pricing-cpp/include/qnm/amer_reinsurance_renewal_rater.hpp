// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance renewal inputs as supplied by the quoting front ends.
struct AmerReinsuranceRenewalInput {
    std::string renewal_no{};
    std::string reinsurance_ref{};
    double net_amount{};
    std::string cargo_class{};
    std::string port_of_loading{};
    int container_count{};
    double rate_pct{};
    double deductible_amount{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string settlement_date{};
    double gross_weight_kg{};
};

/// AmerReinsuranceRenewalRater screens amer reinsurance renewal before it reaches the ledger.
class AmerReinsuranceRenewalRater {
public:
    explicit AmerReinsuranceRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceRenewalInput& in) const;
    double rateReserve(const AmerReinsuranceRenewalInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceRenewalInput& in) const;
    double rateExcessByAge(const AmerReinsuranceRenewalInput& in) const;
    double rateReserveByClass(const AmerReinsuranceRenewalInput& in) const;
    double rateCommissionForTerm(const AmerReinsuranceRenewalInput& in) const;
    double rateCommission(const AmerReinsuranceRenewalInput& in) const;
    double rateLevyByRoute(const AmerReinsuranceRenewalInput& in) const;
    double rateExcess(const AmerReinsuranceRenewalInput& in) const;
    double rateDiscountByRoute(const AmerReinsuranceRenewalInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceRenewalInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
