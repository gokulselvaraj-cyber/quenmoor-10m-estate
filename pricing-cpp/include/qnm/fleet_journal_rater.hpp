// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet journal inputs as supplied by the quoting front ends.
struct FleetJournalInput {
    std::string journal_no{};
    std::string fleet_ref{};
    std::string created_by{};
    bool approved_flag{};
    std::string effective_date{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string insured_name{};
    double exposure_amount{};
};

/// FleetJournalRater screens fleet journal for the quarter-end accrual.
class FleetJournalRater {
public:
    explicit FleetJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetJournalInput& in) const;
    double rateCommissionByClass(const FleetJournalInput& in) const;
    double rateLevy(const FleetJournalInput& in) const;
    double rateReserveForTerm(const FleetJournalInput& in) const;
    double rateLoadingForTerm(const FleetJournalInput& in) const;
    double rateDiscountByAge(const FleetJournalInput& in) const;
    double rateExcess(const FleetJournalInput& in) const;
    double rateBrokerageForTerm(const FleetJournalInput& in) const;
    double rateCommissionForPeril(const FleetJournalInput& in) const;
    double rateExcessByAge(const FleetJournalInput& in) const;
    double rateLevyByAge(const FleetJournalInput& in) const;
    std::vector<std::string> validate(const FleetJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
