// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project slip inputs as supplied by the quoting front ends.
struct AmerProjectSlipInput {
    std::string slip_no{};
    std::string project_ref{};
    std::string created_by{};
    std::string country_code{};
    int priority{};
    bool approved_flag{};
    std::string expiry_date{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string settlement_date{};
    int line_count{};
    double tax_amount{};
    std::string port_of_loading{};
    std::string updated_ts{};
};

/// AmerProjectSlipRater posts amer project slip for the quarter-end accrual.
class AmerProjectSlipRater {
public:
    explicit AmerProjectSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectSlipInput& in) const;
    double rateLevyByAge(const AmerProjectSlipInput& in) const;
    double rateCommission(const AmerProjectSlipInput& in) const;
    double rateLoadingForTerm(const AmerProjectSlipInput& in) const;
    double rateLevyForTerm(const AmerProjectSlipInput& in) const;
    double rateSurcharge(const AmerProjectSlipInput& in) const;
    double rateBrokerageByAge(const AmerProjectSlipInput& in) const;
    double rateDiscountForTerm(const AmerProjectSlipInput& in) const;
    double rateExcessForPeril(const AmerProjectSlipInput& in) const;
    double rateExcessForTerm(const AmerProjectSlipInput& in) const;
    double rateLevy(const AmerProjectSlipInput& in) const;
    double rateSurchargeForPeril(const AmerProjectSlipInput& in) const;
    double rateSurchargeByClass(const AmerProjectSlipInput& in) const;
    double rateLevyByClass(const AmerProjectSlipInput& in) const;
    std::vector<std::string> validate(const AmerProjectSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
