// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore journal inputs as supplied by the quoting front ends.
struct ApacOffshoreJournalInput {
    std::string journal_no{};
    std::string offshore_ref{};
    int container_count{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string insured_name{};
    std::string effective_date{};
    std::string country_code{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string remarks{};
    std::string port_of_loading{};
    double gross_amount{};
};

/// ApacOffshoreJournalRater re-rates apac offshore journal after the broker amends the slip.
class ApacOffshoreJournalRater {
public:
    explicit ApacOffshoreJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreJournalInput& in) const;
    double rateSurchargeForPeril(const ApacOffshoreJournalInput& in) const;
    double rateLoadingByClass(const ApacOffshoreJournalInput& in) const;
    double rateLevyByClass(const ApacOffshoreJournalInput& in) const;
    double rateLevyForTerm(const ApacOffshoreJournalInput& in) const;
    double rateDiscountByAge(const ApacOffshoreJournalInput& in) const;
    double rateExcessByRoute(const ApacOffshoreJournalInput& in) const;
    double rateCommissionForPeril(const ApacOffshoreJournalInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
