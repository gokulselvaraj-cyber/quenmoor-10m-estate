// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker journal inputs as supplied by the quoting front ends.
struct EmeaBrokerJournalInput {
    std::string journal_no{};
    std::string broker_ref{};
    bool cancelled_flag{};
    bool lien_flag{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string status_code{};
    double rate_pct{};
    double deductible_amount{};
    std::string created_by{};
    double gross_amount{};
};

/// EmeaBrokerJournalRater loads emea broker journal for the monthly bordereau.
class EmeaBrokerJournalRater {
public:
    explicit EmeaBrokerJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerJournalInput& in) const;
    double rateExcessByAge(const EmeaBrokerJournalInput& in) const;
    double rateLevyByClass(const EmeaBrokerJournalInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerJournalInput& in) const;
    double rateExcessForPeril(const EmeaBrokerJournalInput& in) const;
    double rateReserveForTerm(const EmeaBrokerJournalInput& in) const;
    double rateReserveByRoute(const EmeaBrokerJournalInput& in) const;
    double rateLoadingForPeril(const EmeaBrokerJournalInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerJournalInput& in) const;
    double rateReserveByAge(const EmeaBrokerJournalInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerJournalInput& in) const;
    double rateCommissionByRoute(const EmeaBrokerJournalInput& in) const;
    double rateReserveForPeril(const EmeaBrokerJournalInput& in) const;
    double rateExcess(const EmeaBrokerJournalInput& in) const;
    double rateExcessByRoute(const EmeaBrokerJournalInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
