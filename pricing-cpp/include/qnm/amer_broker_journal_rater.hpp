// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker journal inputs as supplied by the quoting front ends.
struct AmerBrokerJournalInput {
    std::string journal_no{};
    std::string broker_ref{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string port_of_discharge{};
    double tax_amount{};
    double rate_pct{};
    int container_count{};
    std::string surveyor_ref{};
    double sum_insured{};
};

/// AmerBrokerJournalRater approves amer broker journal ahead of the audit cut-off.
class AmerBrokerJournalRater {
public:
    explicit AmerBrokerJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerJournalInput& in) const;
    double rateExcessByClass(const AmerBrokerJournalInput& in) const;
    double rateSurchargeForTerm(const AmerBrokerJournalInput& in) const;
    double rateLevyForPeril(const AmerBrokerJournalInput& in) const;
    double rateExcessByRoute(const AmerBrokerJournalInput& in) const;
    double rateReserveForPeril(const AmerBrokerJournalInput& in) const;
    double rateSurchargeByAge(const AmerBrokerJournalInput& in) const;
    double rateBrokerageByRoute(const AmerBrokerJournalInput& in) const;
    double rateDiscountForTerm(const AmerBrokerJournalInput& in) const;
    double rateCommissionForPeril(const AmerBrokerJournalInput& in) const;
    std::vector<std::string> validate(const AmerBrokerJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
