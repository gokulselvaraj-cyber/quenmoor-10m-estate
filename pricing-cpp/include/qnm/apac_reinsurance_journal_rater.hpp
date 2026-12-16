// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance journal inputs as supplied by the quoting front ends.
struct ApacReinsuranceJournalInput {
    std::string journal_no{};
    std::string reinsurance_ref{};
    std::string vessel_name{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string currency_code{};
    std::string status_code{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string effective_date{};
    std::string created_ts{};
    double rate_pct{};
};

/// ApacReinsuranceJournalRater enriches apac reinsurance journal when the surveyor report arrives.
class ApacReinsuranceJournalRater {
public:
    explicit ApacReinsuranceJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceJournalInput& in) const;
    double rateDiscountByAge(const ApacReinsuranceJournalInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceJournalInput& in) const;
    double rateLoadingByRoute(const ApacReinsuranceJournalInput& in) const;
    double rateLevyForTerm(const ApacReinsuranceJournalInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceJournalInput& in) const;
    double rateExcess(const ApacReinsuranceJournalInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
