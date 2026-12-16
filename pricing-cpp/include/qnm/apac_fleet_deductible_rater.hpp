// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet deductible inputs as supplied by the quoting front ends.
struct ApacFleetDeductibleInput {
    std::string deductible_no{};
    std::string fleet_ref{};
    std::string broker_ref{};
    double sum_insured{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string port_of_loading{};
    double net_amount{};
    std::string effective_date{};
    double deductible_amount{};
    int quantity{};
    std::string status_code{};
    double gross_amount{};
    std::string settlement_date{};
};

/// ApacFleetDeductibleRater extracts apac fleet deductible ahead of the audit cut-off.
class ApacFleetDeductibleRater {
public:
    explicit ApacFleetDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetDeductibleInput& in) const;
    double rateExcessForPeril(const ApacFleetDeductibleInput& in) const;
    double rateLevyByRoute(const ApacFleetDeductibleInput& in) const;
    double rateSurcharge(const ApacFleetDeductibleInput& in) const;
    double rateDiscountForTerm(const ApacFleetDeductibleInput& in) const;
    double rateExcessByRoute(const ApacFleetDeductibleInput& in) const;
    double rateSurchargeForPeril(const ApacFleetDeductibleInput& in) const;
    double rateBrokerageByClass(const ApacFleetDeductibleInput& in) const;
    double rateDiscountForPeril(const ApacFleetDeductibleInput& in) const;
    double rateReserve(const ApacFleetDeductibleInput& in) const;
    double rateCommissionByAge(const ApacFleetDeductibleInput& in) const;
    std::vector<std::string> validate(const ApacFleetDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
