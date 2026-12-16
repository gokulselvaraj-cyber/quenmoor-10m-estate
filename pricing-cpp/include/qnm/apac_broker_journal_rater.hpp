// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker journal inputs as supplied by the quoting front ends.
struct ApacBrokerJournalInput {
    std::string journal_no{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string surveyor_ref{};
    std::string insured_name{};
    double deductible_amount{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string status_code{};
    double rate_pct{};
    std::string effective_date{};
    std::string created_by{};
    std::string treaty_ref{};
    std::string voyage_ref{};
};

/// ApacBrokerJournalRater flags apac broker journal when the vessel changes flag.
class ApacBrokerJournalRater {
public:
    explicit ApacBrokerJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerJournalInput& in) const;
    double rateReserveByRoute(const ApacBrokerJournalInput& in) const;
    double rateLoading(const ApacBrokerJournalInput& in) const;
    double rateExcessByRoute(const ApacBrokerJournalInput& in) const;
    double rateBrokerageByAge(const ApacBrokerJournalInput& in) const;
    double rateLoadingByAge(const ApacBrokerJournalInput& in) const;
    double rateCommissionForTerm(const ApacBrokerJournalInput& in) const;
    double rateReserveForPeril(const ApacBrokerJournalInput& in) const;
    double rateLoadingByRoute(const ApacBrokerJournalInput& in) const;
    double rateExcess(const ApacBrokerJournalInput& in) const;
    double rateDiscountByClass(const ApacBrokerJournalInput& in) const;
    double rateLevyByAge(const ApacBrokerJournalInput& in) const;
    double rateExcessForTerm(const ApacBrokerJournalInput& in) const;
    std::vector<std::string> validate(const ApacBrokerJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
