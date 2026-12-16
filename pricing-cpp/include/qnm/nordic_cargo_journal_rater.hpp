// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo journal inputs as supplied by the quoting front ends.
struct NordicCargoJournalInput {
    std::string journal_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    std::string remarks{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string expiry_date{};
    bool lien_flag{};
    double gross_amount{};
    double sum_insured{};
    std::string port_of_discharge{};
    int priority{};
    double tax_amount{};
    int container_count{};
};

/// NordicCargoJournalRater loads nordic cargo journal before it reaches the ledger.
class NordicCargoJournalRater {
public:
    explicit NordicCargoJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoJournalInput& in) const;
    double rateLoadingForPeril(const NordicCargoJournalInput& in) const;
    double rateBrokerage(const NordicCargoJournalInput& in) const;
    double rateReserve(const NordicCargoJournalInput& in) const;
    double rateReserveForPeril(const NordicCargoJournalInput& in) const;
    double rateExcessForTerm(const NordicCargoJournalInput& in) const;
    std::vector<std::string> validate(const NordicCargoJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
