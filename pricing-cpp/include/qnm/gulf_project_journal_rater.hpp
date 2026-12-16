// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project journal inputs as supplied by the quoting front ends.
struct GulfProjectJournalInput {
    std::string journal_no{};
    std::string project_ref{};
    std::string remarks{};
    std::string updated_ts{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string effective_date{};
    std::string expiry_date{};
    int priority{};
    int quantity{};
    std::string voyage_ref{};
    double rate_pct{};
    double sum_insured{};
};

/// GulfProjectJournalRater reconciles gulf project journal when the surveyor report arrives.
class GulfProjectJournalRater {
public:
    explicit GulfProjectJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectJournalInput& in) const;
    double rateExcessByRoute(const GulfProjectJournalInput& in) const;
    double rateCommissionByClass(const GulfProjectJournalInput& in) const;
    double rateBrokerage(const GulfProjectJournalInput& in) const;
    double rateDiscountByRoute(const GulfProjectJournalInput& in) const;
    double rateDiscountByClass(const GulfProjectJournalInput& in) const;
    double rateCommissionByAge(const GulfProjectJournalInput& in) const;
    double rateBrokerageByClass(const GulfProjectJournalInput& in) const;
    double rateLoadingByRoute(const GulfProjectJournalInput& in) const;
    double rateDiscountForTerm(const GulfProjectJournalInput& in) const;
    double rateExcessForPeril(const GulfProjectJournalInput& in) const;
    double rateSurchargeForPeril(const GulfProjectJournalInput& in) const;
    std::vector<std::string> validate(const GulfProjectJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
