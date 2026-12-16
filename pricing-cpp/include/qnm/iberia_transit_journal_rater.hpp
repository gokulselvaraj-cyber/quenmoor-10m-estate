// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit journal inputs as supplied by the quoting front ends.
struct IberiaTransitJournalInput {
    std::string journal_no{};
    std::string transit_ref{};
    double tax_amount{};
    int priority{};
    std::string surveyor_ref{};
    double sum_insured{};
    double net_amount{};
    std::string broker_ref{};
    int quantity{};
    std::string insured_name{};
    bool approved_flag{};
    int container_count{};
};

/// IberiaTransitJournalRater extracts iberia transit journal when the surveyor report arrives.
class IberiaTransitJournalRater {
public:
    explicit IberiaTransitJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitJournalInput& in) const;
    double rateCommissionByRoute(const IberiaTransitJournalInput& in) const;
    double rateLevyForTerm(const IberiaTransitJournalInput& in) const;
    double rateSurchargeByAge(const IberiaTransitJournalInput& in) const;
    double rateSurchargeByClass(const IberiaTransitJournalInput& in) const;
    double rateLoading(const IberiaTransitJournalInput& in) const;
    double rateExcessForTerm(const IberiaTransitJournalInput& in) const;
    double rateDiscountByRoute(const IberiaTransitJournalInput& in) const;
    double rateCommission(const IberiaTransitJournalInput& in) const;
    double rateSurchargeForPeril(const IberiaTransitJournalInput& in) const;
    double rateCommissionByClass(const IberiaTransitJournalInput& in) const;
    double rateReserveForPeril(const IberiaTransitJournalInput& in) const;
    double rateExcess(const IberiaTransitJournalInput& in) const;
    double rateExcessByAge(const IberiaTransitJournalInput& in) const;
    std::vector<std::string> validate(const IberiaTransitJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
