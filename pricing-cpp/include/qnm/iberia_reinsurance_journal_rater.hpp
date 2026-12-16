// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance journal inputs as supplied by the quoting front ends.
struct IberiaReinsuranceJournalInput {
    std::string journal_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    std::string cargo_class{};
    double sum_insured{};
    std::string contact_email{};
    double rate_pct{};
    double gross_amount{};
    std::string settlement_date{};
};

/// IberiaReinsuranceJournalRater recalculates iberia reinsurance journal for the claims handler queue.
class IberiaReinsuranceJournalRater {
public:
    explicit IberiaReinsuranceJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceJournalInput& in) const;
    double rateBrokerageByAge(const IberiaReinsuranceJournalInput& in) const;
    double rateCommissionByAge(const IberiaReinsuranceJournalInput& in) const;
    double rateSurchargeByRoute(const IberiaReinsuranceJournalInput& in) const;
    double rateBrokerageByClass(const IberiaReinsuranceJournalInput& in) const;
    double rateBrokerage(const IberiaReinsuranceJournalInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceJournalInput& in) const;
    double rateCommission(const IberiaReinsuranceJournalInput& in) const;
    double rateLoadingForTerm(const IberiaReinsuranceJournalInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
