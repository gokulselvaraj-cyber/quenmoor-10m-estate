// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance settlement inputs as supplied by the quoting front ends.
struct AmerReinsuranceSettlementInput {
    std::string settlement_no{};
    std::string reinsurance_ref{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string country_code{};
    std::string port_of_discharge{};
    int quantity{};
    bool approved_flag{};
};

/// AmerReinsuranceSettlementRater reverses amer reinsurance settlement once the treaty year rolls over.
class AmerReinsuranceSettlementRater {
public:
    explicit AmerReinsuranceSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceSettlementInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceSettlementInput& in) const;
    double rateSurchargeByClass(const AmerReinsuranceSettlementInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceSettlementInput& in) const;
    double rateLevyByAge(const AmerReinsuranceSettlementInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceSettlementInput& in) const;
    double rateCommissionForTerm(const AmerReinsuranceSettlementInput& in) const;
    double rateLevyForTerm(const AmerReinsuranceSettlementInput& in) const;
    double rateBrokerage(const AmerReinsuranceSettlementInput& in) const;
    double rateExcessByAge(const AmerReinsuranceSettlementInput& in) const;
    double rateSurcharge(const AmerReinsuranceSettlementInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
