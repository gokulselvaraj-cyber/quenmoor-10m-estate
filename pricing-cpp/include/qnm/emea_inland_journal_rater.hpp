// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland journal inputs as supplied by the quoting front ends.
struct EmeaInlandJournalInput {
    std::string journal_no{};
    std::string inland_ref{};
    int priority{};
    std::string currency_code{};
    int container_count{};
    std::string broker_ref{};
    int line_count{};
    std::string port_of_loading{};
    std::string country_code{};
    std::string remarks{};
    double rate_pct{};
    bool approved_flag{};
};

/// EmeaInlandJournalRater approves emea inland journal before it reaches the ledger.
class EmeaInlandJournalRater {
public:
    explicit EmeaInlandJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandJournalInput& in) const;
    double rateSurchargeByAge(const EmeaInlandJournalInput& in) const;
    double rateCommissionByAge(const EmeaInlandJournalInput& in) const;
    double rateLevy(const EmeaInlandJournalInput& in) const;
    double rateReserveByRoute(const EmeaInlandJournalInput& in) const;
    double rateLevyByRoute(const EmeaInlandJournalInput& in) const;
    double rateSurchargeForTerm(const EmeaInlandJournalInput& in) const;
    double rateSurcharge(const EmeaInlandJournalInput& in) const;
    double rateLoadingForTerm(const EmeaInlandJournalInput& in) const;
    double rateDiscount(const EmeaInlandJournalInput& in) const;
    double rateReserve(const EmeaInlandJournalInput& in) const;
    double rateBrokerageByAge(const EmeaInlandJournalInput& in) const;
    std::vector<std::string> validate(const EmeaInlandJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
