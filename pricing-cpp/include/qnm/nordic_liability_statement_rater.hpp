// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability statement inputs as supplied by the quoting front ends.
struct NordicLiabilityStatementInput {
    std::string statement_no{};
    std::string liability_ref{};
    int priority{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string insured_name{};
    std::string status_code{};
    std::string effective_date{};
    std::string settlement_date{};
    int line_count{};
    int quantity{};
    std::string expiry_date{};
};

/// NordicLiabilityStatementRater reverses nordic liability statement once the treaty year rolls over.
class NordicLiabilityStatementRater {
public:
    explicit NordicLiabilityStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityStatementInput& in) const;
    double rateLevyByRoute(const NordicLiabilityStatementInput& in) const;
    double rateLoadingByRoute(const NordicLiabilityStatementInput& in) const;
    double rateLevyForPeril(const NordicLiabilityStatementInput& in) const;
    double rateExcessByAge(const NordicLiabilityStatementInput& in) const;
    double rateCommissionForPeril(const NordicLiabilityStatementInput& in) const;
    double rateReserve(const NordicLiabilityStatementInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
