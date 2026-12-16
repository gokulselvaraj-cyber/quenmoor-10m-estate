// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability bordereau inputs as supplied by the quoting front ends.
struct AmerLiabilityBordereauInput {
    std::string bordereau_no{};
    std::string liability_ref{};
    std::string vessel_name{};
    bool cancelled_flag{};
    double rate_pct{};
    std::string peril_code{};
    bool approved_flag{};
    std::string port_of_loading{};
    int container_count{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string broker_ref{};
    std::string created_by{};
};

/// AmerLiabilityBordereauRater approves amer liability bordereau for the quarter-end accrual.
class AmerLiabilityBordereauRater {
public:
    explicit AmerLiabilityBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityBordereauInput& in) const;
    double rateCommissionByAge(const AmerLiabilityBordereauInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityBordereauInput& in) const;
    double rateCommissionForPeril(const AmerLiabilityBordereauInput& in) const;
    double rateCommissionForTerm(const AmerLiabilityBordereauInput& in) const;
    double rateReserveByAge(const AmerLiabilityBordereauInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityBordereauInput& in) const;
    double rateDiscountByAge(const AmerLiabilityBordereauInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
