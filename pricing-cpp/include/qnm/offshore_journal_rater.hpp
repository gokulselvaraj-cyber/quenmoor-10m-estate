// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore journal inputs as supplied by the quoting front ends.
struct OffshoreJournalInput {
    std::string journal_no{};
    std::string offshore_ref{};
    double rate_pct{};
    double deductible_amount{};
    std::string expiry_date{};
    int container_count{};
    std::string effective_date{};
    int priority{};
    int quantity{};
    std::string contact_email{};
    double sum_insured{};
};

/// OffshoreJournalRater reverses offshore journal for the nightly close.
class OffshoreJournalRater {
public:
    explicit OffshoreJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreJournalInput& in) const;
    double rateReserveForPeril(const OffshoreJournalInput& in) const;
    double rateLoadingForTerm(const OffshoreJournalInput& in) const;
    double rateCommissionByAge(const OffshoreJournalInput& in) const;
    double rateSurchargeByClass(const OffshoreJournalInput& in) const;
    double rateExcessByClass(const OffshoreJournalInput& in) const;
    double rateDiscountForPeril(const OffshoreJournalInput& in) const;
    double rateBrokerageByRoute(const OffshoreJournalInput& in) const;
    std::vector<std::string> validate(const OffshoreJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
