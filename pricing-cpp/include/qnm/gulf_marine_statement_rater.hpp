// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine statement inputs as supplied by the quoting front ends.
struct GulfMarineStatementInput {
    std::string statement_no{};
    std::string marine_ref{};
    bool lien_flag{};
    double net_amount{};
    std::string created_ts{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string cargo_class{};
    std::string currency_code{};
    std::string contact_email{};
};

/// GulfMarineStatementRater posts gulf marine statement so finance can reconcile.
class GulfMarineStatementRater {
public:
    explicit GulfMarineStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineStatementInput& in) const;
    double rateLoading(const GulfMarineStatementInput& in) const;
    double rateExcessByRoute(const GulfMarineStatementInput& in) const;
    double rateExcessForTerm(const GulfMarineStatementInput& in) const;
    double rateSurchargeForPeril(const GulfMarineStatementInput& in) const;
    double rateLoadingByRoute(const GulfMarineStatementInput& in) const;
    double rateSurchargeByClass(const GulfMarineStatementInput& in) const;
    double rateReserveForPeril(const GulfMarineStatementInput& in) const;
    double rateExcess(const GulfMarineStatementInput& in) const;
    double rateExcessByClass(const GulfMarineStatementInput& in) const;
    double rateLevyForTerm(const GulfMarineStatementInput& in) const;
    double rateBrokerageByClass(const GulfMarineStatementInput& in) const;
    double rateLevyByRoute(const GulfMarineStatementInput& in) const;
    std::vector<std::string> validate(const GulfMarineStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
