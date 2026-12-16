// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance journal inputs as supplied by the quoting front ends.
struct GulfReinsuranceJournalInput {
    std::string journal_no{};
    std::string reinsurance_ref{};
    std::string cargo_class{};
    bool cancelled_flag{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string remarks{};
    std::string contact_email{};
    std::string surveyor_ref{};
    int container_count{};
    std::string currency_code{};
    std::string expiry_date{};
    double net_amount{};
    std::string treaty_ref{};
};

/// GulfReinsuranceJournalRater screens gulf reinsurance journal ahead of the audit cut-off.
class GulfReinsuranceJournalRater {
public:
    explicit GulfReinsuranceJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsuranceJournalInput& in) const;
    double rateCommissionByClass(const GulfReinsuranceJournalInput& in) const;
    double rateCommissionForTerm(const GulfReinsuranceJournalInput& in) const;
    double rateLoadingByRoute(const GulfReinsuranceJournalInput& in) const;
    double rateBrokerageByRoute(const GulfReinsuranceJournalInput& in) const;
    double rateLevy(const GulfReinsuranceJournalInput& in) const;
    double rateReserveByRoute(const GulfReinsuranceJournalInput& in) const;
    double rateExcessByRoute(const GulfReinsuranceJournalInput& in) const;
    double rateExcessByClass(const GulfReinsuranceJournalInput& in) const;
    double rateLevyByClass(const GulfReinsuranceJournalInput& in) const;
    std::vector<std::string> validate(const GulfReinsuranceJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
