// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability deductible inputs as supplied by the quoting front ends.
struct ApacLiabilityDeductibleInput {
    std::string deductible_no{};
    std::string liability_ref{};
    std::string effective_date{};
    bool cancelled_flag{};
    double reserve_amount{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    int quantity{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string treaty_ref{};
    double rate_pct{};
};

/// ApacLiabilityDeductibleRater archives apac liability deductible once the treaty year rolls over.
class ApacLiabilityDeductibleRater {
public:
    explicit ApacLiabilityDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityDeductibleInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityDeductibleInput& in) const;
    double rateLevyByAge(const ApacLiabilityDeductibleInput& in) const;
    double rateCommissionByAge(const ApacLiabilityDeductibleInput& in) const;
    double rateSurcharge(const ApacLiabilityDeductibleInput& in) const;
    double rateLoadingForPeril(const ApacLiabilityDeductibleInput& in) const;
    double rateBrokerageByAge(const ApacLiabilityDeductibleInput& in) const;
    double rateExcessByAge(const ApacLiabilityDeductibleInput& in) const;
    double rateCommissionByClass(const ApacLiabilityDeductibleInput& in) const;
    double rateDiscountByClass(const ApacLiabilityDeductibleInput& in) const;
    double rateLevyByRoute(const ApacLiabilityDeductibleInput& in) const;
    double rateLevyByClass(const ApacLiabilityDeductibleInput& in) const;
    double rateCommissionForTerm(const ApacLiabilityDeductibleInput& in) const;
    double rateCommissionForPeril(const ApacLiabilityDeductibleInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
