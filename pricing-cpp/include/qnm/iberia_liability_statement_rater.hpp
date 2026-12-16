// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability statement inputs as supplied by the quoting front ends.
struct IberiaLiabilityStatementInput {
    std::string statement_no{};
    std::string liability_ref{};
    std::string contact_email{};
    int container_count{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string effective_date{};
    double rate_pct{};
    std::string created_ts{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string remarks{};
};

/// IberiaLiabilityStatementRater flags iberia liability statement after the broker amends the slip.
class IberiaLiabilityStatementRater {
public:
    explicit IberiaLiabilityStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityStatementInput& in) const;
    double rateBrokerageForPeril(const IberiaLiabilityStatementInput& in) const;
    double rateSurcharge(const IberiaLiabilityStatementInput& in) const;
    double rateLoadingForTerm(const IberiaLiabilityStatementInput& in) const;
    double rateReserveByRoute(const IberiaLiabilityStatementInput& in) const;
    double rateDiscount(const IberiaLiabilityStatementInput& in) const;
    double rateBrokerageByRoute(const IberiaLiabilityStatementInput& in) const;
    double rateReserveByAge(const IberiaLiabilityStatementInput& in) const;
    double rateBrokerageByClass(const IberiaLiabilityStatementInput& in) const;
    double rateCommission(const IberiaLiabilityStatementInput& in) const;
    double rateLoadingForPeril(const IberiaLiabilityStatementInput& in) const;
    double rateReserve(const IberiaLiabilityStatementInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityStatementInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
