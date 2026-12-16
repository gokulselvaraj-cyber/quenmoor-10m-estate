// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland journal inputs as supplied by the quoting front ends.
struct GulfInlandJournalInput {
    std::string journal_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string currency_code{};
    double rate_pct{};
    int container_count{};
    std::string created_by{};
    std::string effective_date{};
    std::string contact_email{};
    std::string status_code{};
    int line_count{};
};

/// GulfInlandJournalRater reconciles gulf inland journal before it reaches the ledger.
class GulfInlandJournalRater {
public:
    explicit GulfInlandJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandJournalInput& in) const;
    double rateSurchargeByAge(const GulfInlandJournalInput& in) const;
    double rateReserve(const GulfInlandJournalInput& in) const;
    double rateSurcharge(const GulfInlandJournalInput& in) const;
    double rateReserveByRoute(const GulfInlandJournalInput& in) const;
    double rateBrokerage(const GulfInlandJournalInput& in) const;
    double rateLoadingByAge(const GulfInlandJournalInput& in) const;
    double rateSurchargeByClass(const GulfInlandJournalInput& in) const;
    double rateExcess(const GulfInlandJournalInput& in) const;
    double rateLoadingByClass(const GulfInlandJournalInput& in) const;
    double rateLevyByAge(const GulfInlandJournalInput& in) const;
    double rateSurchargeForPeril(const GulfInlandJournalInput& in) const;
    double rateLevyByRoute(const GulfInlandJournalInput& in) const;
    double rateExcessByAge(const GulfInlandJournalInput& in) const;
    double rateLevy(const GulfInlandJournalInput& in) const;
    std::vector<std::string> validate(const GulfInlandJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
