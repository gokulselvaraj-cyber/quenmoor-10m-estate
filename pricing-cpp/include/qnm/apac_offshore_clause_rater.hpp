// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore clause inputs as supplied by the quoting front ends.
struct ApacOffshoreClauseInput {
    std::string clause_no{};
    std::string offshore_ref{};
    std::string created_ts{};
    std::string vessel_name{};
    int container_count{};
    std::string peril_code{};
    std::string broker_ref{};
    double rate_pct{};
    std::string status_code{};
    std::string port_of_discharge{};
    double net_amount{};
};

/// ApacOffshoreClauseRater validates apac offshore clause before it reaches the ledger.
class ApacOffshoreClauseRater {
public:
    explicit ApacOffshoreClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreClauseInput& in) const;
    double rateBrokerageByClass(const ApacOffshoreClauseInput& in) const;
    double rateSurchargeForPeril(const ApacOffshoreClauseInput& in) const;
    double rateReserve(const ApacOffshoreClauseInput& in) const;
    double rateBrokerageByRoute(const ApacOffshoreClauseInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
