// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet statement inputs as supplied by the quoting front ends.
struct IberiaFleetStatementInput {
    std::string statement_no{};
    std::string fleet_ref{};
    double deductible_amount{};
    int line_count{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string settlement_date{};
    std::string currency_code{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string voyage_ref{};
};

/// IberiaFleetStatementRater loads iberia fleet statement for the claims handler queue.
class IberiaFleetStatementRater {
public:
    explicit IberiaFleetStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetStatementInput& in) const;
    double rateSurchargeByRoute(const IberiaFleetStatementInput& in) const;
    double rateLoadingForTerm(const IberiaFleetStatementInput& in) const;
    double rateLoadingByRoute(const IberiaFleetStatementInput& in) const;
    double rateBrokerageByClass(const IberiaFleetStatementInput& in) const;
    std::vector<std::string> validate(const IberiaFleetStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
