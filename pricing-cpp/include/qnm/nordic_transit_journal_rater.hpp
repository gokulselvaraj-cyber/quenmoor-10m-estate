// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit journal inputs as supplied by the quoting front ends.
struct NordicTransitJournalInput {
    std::string journal_no{};
    std::string transit_ref{};
    std::string cargo_class{};
    double gross_amount{};
    bool approved_flag{};
    std::string surveyor_ref{};
    double rate_pct{};
    double reserve_amount{};
    bool lien_flag{};
    std::string peril_code{};
    std::string expiry_date{};
    std::string created_by{};
    double tax_amount{};
    std::string updated_ts{};
};

/// NordicTransitJournalRater approves nordic transit journal once the treaty year rolls over.
class NordicTransitJournalRater {
public:
    explicit NordicTransitJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitJournalInput& in) const;
    double rateBrokerageByRoute(const NordicTransitJournalInput& in) const;
    double rateExcessByAge(const NordicTransitJournalInput& in) const;
    double rateDiscountForPeril(const NordicTransitJournalInput& in) const;
    double rateLevyByRoute(const NordicTransitJournalInput& in) const;
    double rateLoadingByRoute(const NordicTransitJournalInput& in) const;
    double rateLoadingForPeril(const NordicTransitJournalInput& in) const;
    double rateSurchargeForPeril(const NordicTransitJournalInput& in) const;
    double rateExcessForPeril(const NordicTransitJournalInput& in) const;
    double rateLevyByClass(const NordicTransitJournalInput& in) const;
    double rateBrokerageForTerm(const NordicTransitJournalInput& in) const;
    std::vector<std::string> validate(const NordicTransitJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
