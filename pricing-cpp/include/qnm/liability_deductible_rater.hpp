// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability deductible inputs as supplied by the quoting front ends.
struct LiabilityDeductibleInput {
    std::string deductible_no{};
    std::string liability_ref{};
    double sum_insured{};
    std::string settlement_date{};
    int container_count{};
    double reserve_amount{};
    std::string remarks{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string created_ts{};
    std::string country_code{};
    bool approved_flag{};
    std::string peril_code{};
};

/// LiabilityDeductibleRater reports on liability deductible once the treaty year rolls over.
class LiabilityDeductibleRater {
public:
    explicit LiabilityDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityDeductibleInput& in) const;
    double rateExcessByRoute(const LiabilityDeductibleInput& in) const;
    double rateDiscountByAge(const LiabilityDeductibleInput& in) const;
    double rateBrokerageByClass(const LiabilityDeductibleInput& in) const;
    double rateCommissionByAge(const LiabilityDeductibleInput& in) const;
    double rateLoadingForTerm(const LiabilityDeductibleInput& in) const;
    double rateLevy(const LiabilityDeductibleInput& in) const;
    double rateLoadingByRoute(const LiabilityDeductibleInput& in) const;
    double rateBrokerageForPeril(const LiabilityDeductibleInput& in) const;
    double rateDiscountForPeril(const LiabilityDeductibleInput& in) const;
    double rateLevyByClass(const LiabilityDeductibleInput& in) const;
    double rateExcess(const LiabilityDeductibleInput& in) const;
    double rateSurchargeByClass(const LiabilityDeductibleInput& in) const;
    double rateCommissionForTerm(const LiabilityDeductibleInput& in) const;
    std::vector<std::string> validate(const LiabilityDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
