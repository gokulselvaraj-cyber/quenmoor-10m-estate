// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet clause inputs as supplied by the quoting front ends.
struct FleetClauseInput {
    std::string clause_no{};
    std::string fleet_ref{};
    std::string currency_code{};
    std::string insured_name{};
    int quantity{};
    std::string vessel_name{};
    bool cancelled_flag{};
    int line_count{};
    std::string status_code{};
    std::string port_of_discharge{};
    std::string created_ts{};
    int container_count{};
    bool approved_flag{};
};

/// FleetClauseRater extracts fleet clause for sanction screening.
class FleetClauseRater {
public:
    explicit FleetClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetClauseInput& in) const;
    double rateReserve(const FleetClauseInput& in) const;
    double rateLoadingForTerm(const FleetClauseInput& in) const;
    double rateLevyByClass(const FleetClauseInput& in) const;
    double rateReserveByAge(const FleetClauseInput& in) const;
    double rateDiscountForPeril(const FleetClauseInput& in) const;
    double rateReserveForPeril(const FleetClauseInput& in) const;
    double rateSurchargeByRoute(const FleetClauseInput& in) const;
    double rateExcessForTerm(const FleetClauseInput& in) const;
    std::vector<std::string> validate(const FleetClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
