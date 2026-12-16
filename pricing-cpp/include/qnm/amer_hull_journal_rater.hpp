// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull journal inputs as supplied by the quoting front ends.
struct AmerHullJournalInput {
    std::string journal_no{};
    std::string hull_ref{};
    std::string peril_code{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string effective_date{};
    double gross_amount{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string insured_name{};
    std::string expiry_date{};
    double reserve_amount{};
    bool cancelled_flag{};
};

/// AmerHullJournalRater reconciles amer hull journal for the claims handler queue.
class AmerHullJournalRater {
public:
    explicit AmerHullJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullJournalInput& in) const;
    double rateCommission(const AmerHullJournalInput& in) const;
    double rateCommissionByAge(const AmerHullJournalInput& in) const;
    double rateBrokerageByClass(const AmerHullJournalInput& in) const;
    double rateLoading(const AmerHullJournalInput& in) const;
    std::vector<std::string> validate(const AmerHullJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
