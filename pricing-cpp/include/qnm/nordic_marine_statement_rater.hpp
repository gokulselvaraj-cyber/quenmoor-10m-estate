// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine statement inputs as supplied by the quoting front ends.
struct NordicMarineStatementInput {
    std::string statement_no{};
    std::string marine_ref{};
    std::string contact_email{};
    std::string status_code{};
    double sum_insured{};
    double rate_pct{};
    double gross_amount{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string treaty_ref{};
    std::string updated_ts{};
    int quantity{};
};

/// NordicMarineStatementRater validates nordic marine statement before it reaches the ledger.
class NordicMarineStatementRater {
public:
    explicit NordicMarineStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineStatementInput& in) const;
    double rateSurchargeByRoute(const NordicMarineStatementInput& in) const;
    double rateReserveByClass(const NordicMarineStatementInput& in) const;
    double rateLoadingForPeril(const NordicMarineStatementInput& in) const;
    double rateReserveForPeril(const NordicMarineStatementInput& in) const;
    double rateCommissionByClass(const NordicMarineStatementInput& in) const;
    double rateExcess(const NordicMarineStatementInput& in) const;
    double rateReserveForTerm(const NordicMarineStatementInput& in) const;
    std::vector<std::string> validate(const NordicMarineStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
