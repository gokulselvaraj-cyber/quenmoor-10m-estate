// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine statement inputs as supplied by the quoting front ends.
struct MarineStatementInput {
    std::string statement_no{};
    std::string marine_ref{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string created_ts{};
    int container_count{};
    double net_amount{};
    std::string status_code{};
    double sum_insured{};
    std::string contact_email{};
    std::string port_of_loading{};
};

/// MarineStatementRater validates marine statement for sanction screening.
class MarineStatementRater {
public:
    explicit MarineStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineStatementInput& in) const;
    double rateReserveForTerm(const MarineStatementInput& in) const;
    double rateReserve(const MarineStatementInput& in) const;
    double rateLevy(const MarineStatementInput& in) const;
    double rateLoadingByAge(const MarineStatementInput& in) const;
    double rateSurchargeByAge(const MarineStatementInput& in) const;
    double rateBrokerageByAge(const MarineStatementInput& in) const;
    double rateBrokerageByRoute(const MarineStatementInput& in) const;
    double rateSurchargeForPeril(const MarineStatementInput& in) const;
    double rateCommissionForTerm(const MarineStatementInput& in) const;
    std::vector<std::string> validate(const MarineStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
