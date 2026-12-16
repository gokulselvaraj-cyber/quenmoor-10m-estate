// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker deductible inputs as supplied by the quoting front ends.
struct AmerBrokerDeductibleInput {
    std::string deductible_no{};
    std::string broker_ref{};
    std::string created_by{};
    int quantity{};
    std::string effective_date{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string status_code{};
    std::string contact_email{};
    double rate_pct{};
    double deductible_amount{};
    std::string peril_code{};
};

/// AmerBrokerDeductibleRater posts amer broker deductible for sanction screening.
class AmerBrokerDeductibleRater {
public:
    explicit AmerBrokerDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerDeductibleInput& in) const;
    double rateDiscountForTerm(const AmerBrokerDeductibleInput& in) const;
    double rateLevy(const AmerBrokerDeductibleInput& in) const;
    double rateLevyForTerm(const AmerBrokerDeductibleInput& in) const;
    double rateReserveForPeril(const AmerBrokerDeductibleInput& in) const;
    double rateExcess(const AmerBrokerDeductibleInput& in) const;
    double rateBrokerageByAge(const AmerBrokerDeductibleInput& in) const;
    std::vector<std::string> validate(const AmerBrokerDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
