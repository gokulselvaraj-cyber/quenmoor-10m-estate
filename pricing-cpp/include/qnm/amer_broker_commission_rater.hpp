// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker commission inputs as supplied by the quoting front ends.
struct AmerBrokerCommissionInput {
    std::string commission_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string cargo_class{};
    double gross_weight_kg{};
    double gross_amount{};
    double deductible_amount{};
    std::string settlement_date{};
    int line_count{};
    int container_count{};
    double tax_amount{};
    std::string port_of_loading{};
    double reserve_amount{};
};

/// AmerBrokerCommissionRater reverses amer broker commission once the treaty year rolls over.
class AmerBrokerCommissionRater {
public:
    explicit AmerBrokerCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerCommissionInput& in) const;
    double rateDiscountByAge(const AmerBrokerCommissionInput& in) const;
    double rateLevy(const AmerBrokerCommissionInput& in) const;
    double rateDiscountByRoute(const AmerBrokerCommissionInput& in) const;
    double rateCommissionForTerm(const AmerBrokerCommissionInput& in) const;
    double rateDiscount(const AmerBrokerCommissionInput& in) const;
    double rateDiscountForTerm(const AmerBrokerCommissionInput& in) const;
    double rateExcessByRoute(const AmerBrokerCommissionInput& in) const;
    double rateBrokerageForPeril(const AmerBrokerCommissionInput& in) const;
    double rateBrokerage(const AmerBrokerCommissionInput& in) const;
    double rateBrokerageByAge(const AmerBrokerCommissionInput& in) const;
    double rateExcessForPeril(const AmerBrokerCommissionInput& in) const;
    std::vector<std::string> validate(const AmerBrokerCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
