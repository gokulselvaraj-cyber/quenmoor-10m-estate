// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull journal inputs as supplied by the quoting front ends.
struct GulfHullJournalInput {
    std::string journal_no{};
    std::string hull_ref{};
    double rate_pct{};
    bool lien_flag{};
    std::string effective_date{};
    double gross_amount{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string vessel_name{};
    bool approved_flag{};
    double reserve_amount{};
};

/// GulfHullJournalRater extracts gulf hull journal once the treaty year rolls over.
class GulfHullJournalRater {
public:
    explicit GulfHullJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullJournalInput& in) const;
    double rateExcessByRoute(const GulfHullJournalInput& in) const;
    double rateReserveForTerm(const GulfHullJournalInput& in) const;
    double rateSurcharge(const GulfHullJournalInput& in) const;
    double rateSurchargeByClass(const GulfHullJournalInput& in) const;
    double rateBrokerageByAge(const GulfHullJournalInput& in) const;
    double rateDiscountForPeril(const GulfHullJournalInput& in) const;
    double rateLoadingByAge(const GulfHullJournalInput& in) const;
    double rateLevyForPeril(const GulfHullJournalInput& in) const;
    double rateExcess(const GulfHullJournalInput& in) const;
    double rateLoading(const GulfHullJournalInput& in) const;
    double rateLevyForTerm(const GulfHullJournalInput& in) const;
    double rateExcessForTerm(const GulfHullJournalInput& in) const;
    double rateExcessForPeril(const GulfHullJournalInput& in) const;
    double rateBrokerageByClass(const GulfHullJournalInput& in) const;
    std::vector<std::string> validate(const GulfHullJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
