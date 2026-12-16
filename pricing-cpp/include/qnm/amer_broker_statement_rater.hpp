// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker statement inputs as supplied by the quoting front ends.
struct AmerBrokerStatementInput {
    std::string statement_no{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string remarks{};
    std::string voyage_ref{};
    int quantity{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string contact_email{};
    int line_count{};
    std::string effective_date{};
    bool lien_flag{};
};

/// AmerBrokerStatementRater extracts amer broker statement for the monthly bordereau.
class AmerBrokerStatementRater {
public:
    explicit AmerBrokerStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerStatementInput& in) const;
    double rateSurchargeByRoute(const AmerBrokerStatementInput& in) const;
    double rateExcessForPeril(const AmerBrokerStatementInput& in) const;
    double rateCommissionByRoute(const AmerBrokerStatementInput& in) const;
    double rateReserveForTerm(const AmerBrokerStatementInput& in) const;
    double rateDiscount(const AmerBrokerStatementInput& in) const;
    double rateBrokerageByAge(const AmerBrokerStatementInput& in) const;
    double rateLevyByAge(const AmerBrokerStatementInput& in) const;
    double rateBrokerageByRoute(const AmerBrokerStatementInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerStatementInput& in) const;
    double rateReserveForPeril(const AmerBrokerStatementInput& in) const;
    std::vector<std::string> validate(const AmerBrokerStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
