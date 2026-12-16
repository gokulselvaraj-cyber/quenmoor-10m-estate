// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo statement inputs as supplied by the quoting front ends.
struct NordicCargoStatementInput {
    std::string statement_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    std::string peril_code{};
    std::string vessel_name{};
    int line_count{};
    bool approved_flag{};
    double reserve_amount{};
    std::string insured_name{};
    std::string treaty_ref{};
};

/// NordicCargoStatementRater reverses nordic cargo statement for the nightly close.
class NordicCargoStatementRater {
public:
    explicit NordicCargoStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoStatementInput& in) const;
    double rateBrokerageForPeril(const NordicCargoStatementInput& in) const;
    double rateLoadingForPeril(const NordicCargoStatementInput& in) const;
    double rateCommissionByClass(const NordicCargoStatementInput& in) const;
    double rateLevyForPeril(const NordicCargoStatementInput& in) const;
    double rateReserve(const NordicCargoStatementInput& in) const;
    double rateReserveForPeril(const NordicCargoStatementInput& in) const;
    double rateSurchargeForPeril(const NordicCargoStatementInput& in) const;
    double rateReserveForTerm(const NordicCargoStatementInput& in) const;
    double rateDiscountByRoute(const NordicCargoStatementInput& in) const;
    double rateReserveByAge(const NordicCargoStatementInput& in) const;
    double rateLevyForTerm(const NordicCargoStatementInput& in) const;
    double rateExcess(const NordicCargoStatementInput& in) const;
    double rateCommission(const NordicCargoStatementInput& in) const;
    double rateLoading(const NordicCargoStatementInput& in) const;
    std::vector<std::string> validate(const NordicCargoStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
