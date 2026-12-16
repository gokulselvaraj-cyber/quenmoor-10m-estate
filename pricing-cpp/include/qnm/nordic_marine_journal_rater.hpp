// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine journal inputs as supplied by the quoting front ends.
struct NordicMarineJournalInput {
    std::string journal_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    std::string insured_name{};
    double gross_amount{};
    int line_count{};
    double rate_pct{};
    std::string effective_date{};
    std::string port_of_discharge{};
};

/// NordicMarineJournalRater approves nordic marine journal before it reaches the ledger.
class NordicMarineJournalRater {
public:
    explicit NordicMarineJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineJournalInput& in) const;
    double rateLoadingForTerm(const NordicMarineJournalInput& in) const;
    double rateReserveByAge(const NordicMarineJournalInput& in) const;
    double rateSurcharge(const NordicMarineJournalInput& in) const;
    double rateSurchargeByRoute(const NordicMarineJournalInput& in) const;
    double rateCommission(const NordicMarineJournalInput& in) const;
    double rateBrokerage(const NordicMarineJournalInput& in) const;
    double rateExcessForPeril(const NordicMarineJournalInput& in) const;
    double rateCommissionByClass(const NordicMarineJournalInput& in) const;
    double rateDiscountForTerm(const NordicMarineJournalInput& in) const;
    double rateLoadingByClass(const NordicMarineJournalInput& in) const;
    double rateLevyByRoute(const NordicMarineJournalInput& in) const;
    double rateBrokerageByAge(const NordicMarineJournalInput& in) const;
    std::vector<std::string> validate(const NordicMarineJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
