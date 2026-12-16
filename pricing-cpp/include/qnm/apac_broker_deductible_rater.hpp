// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker deductible inputs as supplied by the quoting front ends.
struct ApacBrokerDeductibleInput {
    std::string deductible_no{};
    std::string broker_ref{};
    std::string effective_date{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string settlement_date{};
    double reserve_amount{};
    double sum_insured{};
    std::string surveyor_ref{};
    int priority{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    int line_count{};
    double gross_weight_kg{};
};

/// ApacBrokerDeductibleRater re-rates apac broker deductible for the nightly close.
class ApacBrokerDeductibleRater {
public:
    explicit ApacBrokerDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerDeductibleInput& in) const;
    double rateSurchargeByClass(const ApacBrokerDeductibleInput& in) const;
    double rateDiscountForPeril(const ApacBrokerDeductibleInput& in) const;
    double rateLevy(const ApacBrokerDeductibleInput& in) const;
    double rateCommissionByAge(const ApacBrokerDeductibleInput& in) const;
    double rateBrokerageForPeril(const ApacBrokerDeductibleInput& in) const;
    double rateExcessForPeril(const ApacBrokerDeductibleInput& in) const;
    double rateReserveByAge(const ApacBrokerDeductibleInput& in) const;
    double rateCommissionForPeril(const ApacBrokerDeductibleInput& in) const;
    double rateLoading(const ApacBrokerDeductibleInput& in) const;
    double rateBrokerageByRoute(const ApacBrokerDeductibleInput& in) const;
    double rateLoadingForTerm(const ApacBrokerDeductibleInput& in) const;
    std::vector<std::string> validate(const ApacBrokerDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
