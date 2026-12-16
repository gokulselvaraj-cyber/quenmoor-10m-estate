// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet journal inputs as supplied by the quoting front ends.
struct IberiaFleetJournalInput {
    std::string journal_no{};
    std::string fleet_ref{};
    std::string treaty_ref{};
    std::string vessel_name{};
    int quantity{};
    double gross_amount{};
    double reserve_amount{};
    std::string effective_date{};
    double rate_pct{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string insured_name{};
};

/// IberiaFleetJournalRater allocates iberia fleet journal for the claims handler queue.
class IberiaFleetJournalRater {
public:
    explicit IberiaFleetJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetJournalInput& in) const;
    double rateLevyByAge(const IberiaFleetJournalInput& in) const;
    double rateLoadingForTerm(const IberiaFleetJournalInput& in) const;
    double rateExcessForPeril(const IberiaFleetJournalInput& in) const;
    double rateCommissionByRoute(const IberiaFleetJournalInput& in) const;
    double rateReserveByClass(const IberiaFleetJournalInput& in) const;
    double rateDiscountByAge(const IberiaFleetJournalInput& in) const;
    double rateExcessByAge(const IberiaFleetJournalInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetJournalInput& in) const;
    double rateReserveForPeril(const IberiaFleetJournalInput& in) const;
    double rateExcessByClass(const IberiaFleetJournalInput& in) const;
    double rateReserveByRoute(const IberiaFleetJournalInput& in) const;
    std::vector<std::string> validate(const IberiaFleetJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
