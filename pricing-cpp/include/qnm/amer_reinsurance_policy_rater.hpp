// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance policy inputs as supplied by the quoting front ends.
struct AmerReinsurancePolicyInput {
    std::string policy_no{};
    std::string reinsurance_ref{};
    std::string peril_code{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string created_by{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string vessel_name{};
    int line_count{};
    std::string cargo_class{};
};

/// AmerReinsurancePolicyRater extracts amer reinsurance policy for the quarter-end accrual.
class AmerReinsurancePolicyRater {
public:
    explicit AmerReinsurancePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsurancePolicyInput& in) const;
    double rateCommissionByRoute(const AmerReinsurancePolicyInput& in) const;
    double rateBrokerageForTerm(const AmerReinsurancePolicyInput& in) const;
    double rateSurchargeForTerm(const AmerReinsurancePolicyInput& in) const;
    double rateBrokerageByRoute(const AmerReinsurancePolicyInput& in) const;
    double rateLevyForPeril(const AmerReinsurancePolicyInput& in) const;
    double rateExcessForPeril(const AmerReinsurancePolicyInput& in) const;
    double rateDiscountByAge(const AmerReinsurancePolicyInput& in) const;
    double rateReserveForPeril(const AmerReinsurancePolicyInput& in) const;
    double rateSurchargeByAge(const AmerReinsurancePolicyInput& in) const;
    double rateBrokerageByAge(const AmerReinsurancePolicyInput& in) const;
    double rateDiscountForPeril(const AmerReinsurancePolicyInput& in) const;
    double rateDiscountByClass(const AmerReinsurancePolicyInput& in) const;
    double rateCommissionForPeril(const AmerReinsurancePolicyInput& in) const;
    double rateLoading(const AmerReinsurancePolicyInput& in) const;
    std::vector<std::string> validate(const AmerReinsurancePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
