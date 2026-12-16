// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage journal inputs as supplied by the quoting front ends.
struct IberiaStorageJournalInput {
    std::string journal_no{};
    std::string storage_ref{};
    double net_amount{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string insured_name{};
    bool lien_flag{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    std::string created_ts{};
    double gross_amount{};
    std::string broker_ref{};
};

/// IberiaStorageJournalRater screens iberia storage journal ahead of the audit cut-off.
class IberiaStorageJournalRater {
public:
    explicit IberiaStorageJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageJournalInput& in) const;
    double rateBrokerageByRoute(const IberiaStorageJournalInput& in) const;
    double rateExcessForTerm(const IberiaStorageJournalInput& in) const;
    double rateLevyForTerm(const IberiaStorageJournalInput& in) const;
    double rateLevyByAge(const IberiaStorageJournalInput& in) const;
    std::vector<std::string> validate(const IberiaStorageJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
