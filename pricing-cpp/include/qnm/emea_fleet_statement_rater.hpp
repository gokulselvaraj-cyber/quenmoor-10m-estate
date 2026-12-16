// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet statement inputs as supplied by the quoting front ends.
struct EmeaFleetStatementInput {
    std::string statement_no{};
    std::string fleet_ref{};
    std::string created_by{};
    std::string vessel_name{};
    int quantity{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string created_ts{};
    std::string status_code{};
    double net_amount{};
    std::string voyage_ref{};
    std::string broker_ref{};
    std::string remarks{};
};

/// EmeaFleetStatementRater loads emea fleet statement for sanction screening.
class EmeaFleetStatementRater {
public:
    explicit EmeaFleetStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetStatementInput& in) const;
    double rateSurchargeByClass(const EmeaFleetStatementInput& in) const;
    double rateReserveForTerm(const EmeaFleetStatementInput& in) const;
    double rateLoading(const EmeaFleetStatementInput& in) const;
    double rateExcessForPeril(const EmeaFleetStatementInput& in) const;
    double rateLevyForPeril(const EmeaFleetStatementInput& in) const;
    double rateSurchargeForTerm(const EmeaFleetStatementInput& in) const;
    double rateReserveByAge(const EmeaFleetStatementInput& in) const;
    double rateCommissionForTerm(const EmeaFleetStatementInput& in) const;
    double rateReserveForPeril(const EmeaFleetStatementInput& in) const;
    std::vector<std::string> validate(const EmeaFleetStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
