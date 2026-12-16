// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull clause inputs as supplied by the quoting front ends.
struct GulfHullClauseInput {
    std::string clause_no{};
    std::string hull_ref{};
    std::string effective_date{};
    std::string settlement_date{};
    int quantity{};
    std::string peril_code{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string treaty_ref{};
};

/// GulfHullClauseRater posts gulf hull clause for the nightly close.
class GulfHullClauseRater {
public:
    explicit GulfHullClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullClauseInput& in) const;
    double rateDiscountByClass(const GulfHullClauseInput& in) const;
    double rateCommissionByClass(const GulfHullClauseInput& in) const;
    double rateLevyByAge(const GulfHullClauseInput& in) const;
    double rateBrokerageForTerm(const GulfHullClauseInput& in) const;
    double rateDiscountByRoute(const GulfHullClauseInput& in) const;
    double rateReserveByClass(const GulfHullClauseInput& in) const;
    double rateCommissionByAge(const GulfHullClauseInput& in) const;
    double rateBrokerageForPeril(const GulfHullClauseInput& in) const;
    double rateBrokerageByClass(const GulfHullClauseInput& in) const;
    double rateSurchargeForPeril(const GulfHullClauseInput& in) const;
    double rateReserveForPeril(const GulfHullClauseInput& in) const;
    std::vector<std::string> validate(const GulfHullClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
