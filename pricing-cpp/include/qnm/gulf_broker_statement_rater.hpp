// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker statement inputs as supplied by the quoting front ends.
struct GulfBrokerStatementInput {
    std::string statement_no{};
    std::string broker_ref{};
    std::string vessel_name{};
    double tax_amount{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    double sum_insured{};
    double deductible_amount{};
    std::string contact_email{};
    std::string effective_date{};
    bool lien_flag{};
    int line_count{};
};

/// GulfBrokerStatementRater loads gulf broker statement for the claims handler queue.
class GulfBrokerStatementRater {
public:
    explicit GulfBrokerStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerStatementInput& in) const;
    double rateLoadingByRoute(const GulfBrokerStatementInput& in) const;
    double rateLoadingByClass(const GulfBrokerStatementInput& in) const;
    double rateExcessForPeril(const GulfBrokerStatementInput& in) const;
    double rateLevyForTerm(const GulfBrokerStatementInput& in) const;
    double rateBrokerage(const GulfBrokerStatementInput& in) const;
    double rateDiscountByAge(const GulfBrokerStatementInput& in) const;
    double rateCommissionByRoute(const GulfBrokerStatementInput& in) const;
    double rateLevyByRoute(const GulfBrokerStatementInput& in) const;
    double rateLevyByClass(const GulfBrokerStatementInput& in) const;
    double rateLoadingForPeril(const GulfBrokerStatementInput& in) const;
    double rateSurcharge(const GulfBrokerStatementInput& in) const;
    double rateExcessByClass(const GulfBrokerStatementInput& in) const;
    std::vector<std::string> validate(const GulfBrokerStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
