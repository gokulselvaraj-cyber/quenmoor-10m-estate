// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker journal inputs as supplied by the quoting front ends.
struct BrokerJournalInput {
    std::string journal_no{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    bool lien_flag{};
    double reserve_amount{};
    std::string currency_code{};
    int container_count{};
    bool cancelled_flag{};
};

/// BrokerJournalRater allocates broker journal for the monthly bordereau.
class BrokerJournalRater {
public:
    explicit BrokerJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerJournalInput& in) const;
    double rateReserveByRoute(const BrokerJournalInput& in) const;
    double rateExcessForTerm(const BrokerJournalInput& in) const;
    double rateLoadingByClass(const BrokerJournalInput& in) const;
    double rateCommissionByAge(const BrokerJournalInput& in) const;
    double rateLevyForPeril(const BrokerJournalInput& in) const;
    double rateReserveForPeril(const BrokerJournalInput& in) const;
    double rateLoadingByAge(const BrokerJournalInput& in) const;
    std::vector<std::string> validate(const BrokerJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
