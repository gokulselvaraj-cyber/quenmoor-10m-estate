// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker statement inputs as supplied by the quoting front ends.
struct NordicBrokerStatementInput {
    std::string statement_no{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string effective_date{};
    double rate_pct{};
    std::string contact_email{};
    std::string created_ts{};
    bool cancelled_flag{};
    double gross_amount{};
    int line_count{};
};

/// NordicBrokerStatementRater loads nordic broker statement when the surveyor report arrives.
class NordicBrokerStatementRater {
public:
    explicit NordicBrokerStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerStatementInput& in) const;
    double rateReserveByAge(const NordicBrokerStatementInput& in) const;
    double rateCommissionForTerm(const NordicBrokerStatementInput& in) const;
    double rateBrokerage(const NordicBrokerStatementInput& in) const;
    double rateReserveForPeril(const NordicBrokerStatementInput& in) const;
    double rateExcessByAge(const NordicBrokerStatementInput& in) const;
    double rateLoadingByClass(const NordicBrokerStatementInput& in) const;
    double rateLoadingForTerm(const NordicBrokerStatementInput& in) const;
    double rateExcess(const NordicBrokerStatementInput& in) const;
    double rateBrokerageByAge(const NordicBrokerStatementInput& in) const;
    double rateCommissionByRoute(const NordicBrokerStatementInput& in) const;
    double rateLoadingByRoute(const NordicBrokerStatementInput& in) const;
    double rateReserveByRoute(const NordicBrokerStatementInput& in) const;
    double rateSurcharge(const NordicBrokerStatementInput& in) const;
    std::vector<std::string> validate(const NordicBrokerStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
