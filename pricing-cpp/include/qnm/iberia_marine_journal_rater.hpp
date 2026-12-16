// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine journal inputs as supplied by the quoting front ends.
struct IberiaMarineJournalInput {
    std::string journal_no{};
    std::string marine_ref{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string created_by{};
    int priority{};
    int container_count{};
    std::string treaty_ref{};
    std::string updated_ts{};
    double deductible_amount{};
    std::string contact_email{};
    int quantity{};
    std::string created_ts{};
};

/// IberiaMarineJournalRater allocates iberia marine journal for the claims handler queue.
class IberiaMarineJournalRater {
public:
    explicit IberiaMarineJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineJournalInput& in) const;
    double rateExcessForTerm(const IberiaMarineJournalInput& in) const;
    double rateSurchargeByClass(const IberiaMarineJournalInput& in) const;
    double rateLevyForTerm(const IberiaMarineJournalInput& in) const;
    double rateCommission(const IberiaMarineJournalInput& in) const;
    double rateReserveByClass(const IberiaMarineJournalInput& in) const;
    double rateDiscount(const IberiaMarineJournalInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineJournalInput& in) const;
    double rateBrokerageForPeril(const IberiaMarineJournalInput& in) const;
    double rateLoading(const IberiaMarineJournalInput& in) const;
    std::vector<std::string> validate(const IberiaMarineJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
