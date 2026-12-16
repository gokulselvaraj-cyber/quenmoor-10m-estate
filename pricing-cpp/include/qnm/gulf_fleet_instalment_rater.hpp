// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet instalment inputs as supplied by the quoting front ends.
struct GulfFleetInstalmentInput {
    std::string instalment_no{};
    std::string fleet_ref{};
    double sum_insured{};
    std::string updated_ts{};
    int line_count{};
    double rate_pct{};
    std::string effective_date{};
    double gross_amount{};
    std::string settlement_date{};
};

/// GulfFleetInstalmentRater validates gulf fleet instalment for the claims handler queue.
class GulfFleetInstalmentRater {
public:
    explicit GulfFleetInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetInstalmentInput& in) const;
    double rateSurchargeByRoute(const GulfFleetInstalmentInput& in) const;
    double rateLevyForPeril(const GulfFleetInstalmentInput& in) const;
    double rateLevyByClass(const GulfFleetInstalmentInput& in) const;
    double rateCommissionForTerm(const GulfFleetInstalmentInput& in) const;
    double rateLevyByRoute(const GulfFleetInstalmentInput& in) const;
    double rateExcessByRoute(const GulfFleetInstalmentInput& in) const;
    double rateReserveForPeril(const GulfFleetInstalmentInput& in) const;
    std::vector<std::string> validate(const GulfFleetInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
