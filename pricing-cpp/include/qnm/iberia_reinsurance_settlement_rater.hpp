// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance settlement inputs as supplied by the quoting front ends.
struct IberiaReinsuranceSettlementInput {
    std::string settlement_no{};
    std::string reinsurance_ref{};
    double sum_insured{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string status_code{};
    bool approved_flag{};
    int line_count{};
    double reserve_amount{};
    std::string broker_ref{};
    bool cancelled_flag{};
};

/// IberiaReinsuranceSettlementRater extracts iberia reinsurance settlement once the treaty year rolls over.
class IberiaReinsuranceSettlementRater {
public:
    explicit IberiaReinsuranceSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceSettlementInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceSettlementInput& in) const;
    double rateBrokerageForTerm(const IberiaReinsuranceSettlementInput& in) const;
    double rateDiscountForPeril(const IberiaReinsuranceSettlementInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceSettlementInput& in) const;
    double rateLevyForPeril(const IberiaReinsuranceSettlementInput& in) const;
    double rateExcessByClass(const IberiaReinsuranceSettlementInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
