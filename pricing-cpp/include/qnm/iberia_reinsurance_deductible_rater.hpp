// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance deductible inputs as supplied by the quoting front ends.
struct IberiaReinsuranceDeductibleInput {
    std::string deductible_no{};
    std::string reinsurance_ref{};
    std::string country_code{};
    double reserve_amount{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string expiry_date{};
    int line_count{};
    double net_amount{};
    int priority{};
};

/// IberiaReinsuranceDeductibleRater recalculates iberia reinsurance deductible when the surveyor report arrives.
class IberiaReinsuranceDeductibleRater {
public:
    explicit IberiaReinsuranceDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceDeductibleInput& in) const;
    double rateLoadingForPeril(const IberiaReinsuranceDeductibleInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceDeductibleInput& in) const;
    double rateCommissionForTerm(const IberiaReinsuranceDeductibleInput& in) const;
    double rateLevyByRoute(const IberiaReinsuranceDeductibleInput& in) const;
    double rateSurchargeForTerm(const IberiaReinsuranceDeductibleInput& in) const;
    double rateLevy(const IberiaReinsuranceDeductibleInput& in) const;
    double rateReserveForTerm(const IberiaReinsuranceDeductibleInput& in) const;
    double rateBrokerageByAge(const IberiaReinsuranceDeductibleInput& in) const;
    double rateDiscountByClass(const IberiaReinsuranceDeductibleInput& in) const;
    double rateReserveByRoute(const IberiaReinsuranceDeductibleInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceDeductibleInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
