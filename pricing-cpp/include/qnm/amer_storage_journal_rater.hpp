// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage journal inputs as supplied by the quoting front ends.
struct AmerStorageJournalInput {
    std::string journal_no{};
    std::string storage_ref{};
    double gross_weight_kg{};
    double sum_insured{};
    bool lien_flag{};
    std::string created_by{};
    int priority{};
    std::string effective_date{};
    std::string treaty_ref{};
    std::string created_ts{};
    double reserve_amount{};
    std::string surveyor_ref{};
};

/// AmerStorageJournalRater recalculates amer storage journal ahead of the audit cut-off.
class AmerStorageJournalRater {
public:
    explicit AmerStorageJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageJournalInput& in) const;
    double rateSurchargeForTerm(const AmerStorageJournalInput& in) const;
    double rateDiscountByClass(const AmerStorageJournalInput& in) const;
    double rateBrokerageForPeril(const AmerStorageJournalInput& in) const;
    double rateBrokerageByAge(const AmerStorageJournalInput& in) const;
    double rateCommissionByAge(const AmerStorageJournalInput& in) const;
    double rateExcessByClass(const AmerStorageJournalInput& in) const;
    double rateLoadingByRoute(const AmerStorageJournalInput& in) const;
    double rateExcessForPeril(const AmerStorageJournalInput& in) const;
    double rateSurcharge(const AmerStorageJournalInput& in) const;
    double rateBrokerage(const AmerStorageJournalInput& in) const;
    double rateLoadingForPeril(const AmerStorageJournalInput& in) const;
    std::vector<std::string> validate(const AmerStorageJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
