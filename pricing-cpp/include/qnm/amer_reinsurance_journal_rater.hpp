// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance journal inputs as supplied by the quoting front ends.
struct AmerReinsuranceJournalInput {
    std::string journal_no{};
    std::string reinsurance_ref{};
    std::string insured_name{};
    int container_count{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    int line_count{};
    std::string created_ts{};
    double rate_pct{};
};

/// AmerReinsuranceJournalRater reports on amer reinsurance journal for the claims handler queue.
class AmerReinsuranceJournalRater {
public:
    explicit AmerReinsuranceJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceJournalInput& in) const;
    double rateLevy(const AmerReinsuranceJournalInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceJournalInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceJournalInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceJournalInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceJournalInput& in) const;
    double rateCommissionByClass(const AmerReinsuranceJournalInput& in) const;
    double rateCommissionByAge(const AmerReinsuranceJournalInput& in) const;
    double rateReserveByRoute(const AmerReinsuranceJournalInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceJournalInput& in) const;
    double rateSurchargeForPeril(const AmerReinsuranceJournalInput& in) const;
    double rateLevyForTerm(const AmerReinsuranceJournalInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
