// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project statement inputs as supplied by the quoting front ends.
struct EmeaProjectStatementInput {
    std::string statement_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string treaty_ref{};
    int quantity{};
    std::string voyage_ref{};
    std::string effective_date{};
    double rate_pct{};
    std::string peril_code{};
};

/// EmeaProjectStatementRater recalculates emea project statement ahead of the audit cut-off.
class EmeaProjectStatementRater {
public:
    explicit EmeaProjectStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectStatementInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectStatementInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectStatementInput& in) const;
    double rateBrokerageForPeril(const EmeaProjectStatementInput& in) const;
    double rateExcess(const EmeaProjectStatementInput& in) const;
    double rateSurchargeByClass(const EmeaProjectStatementInput& in) const;
    double rateReserveForTerm(const EmeaProjectStatementInput& in) const;
    double rateCommissionForTerm(const EmeaProjectStatementInput& in) const;
    double rateExcessByClass(const EmeaProjectStatementInput& in) const;
    std::vector<std::string> validate(const EmeaProjectStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
