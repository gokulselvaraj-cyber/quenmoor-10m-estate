// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability journal inputs as supplied by the quoting front ends.
struct EmeaLiabilityJournalInput {
    std::string journal_no{};
    std::string liability_ref{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string remarks{};
    int quantity{};
    double gross_amount{};
    int container_count{};
};

/// EmeaLiabilityJournalRater posts emea liability journal when the vessel changes flag.
class EmeaLiabilityJournalRater {
public:
    explicit EmeaLiabilityJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityJournalInput& in) const;
    double rateReserveByClass(const EmeaLiabilityJournalInput& in) const;
    double rateExcessForTerm(const EmeaLiabilityJournalInput& in) const;
    double rateLevyByRoute(const EmeaLiabilityJournalInput& in) const;
    double rateDiscountByAge(const EmeaLiabilityJournalInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityJournalInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityJournalInput& in) const;
    double rateBrokerageByAge(const EmeaLiabilityJournalInput& in) const;
    double rateCommissionByClass(const EmeaLiabilityJournalInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityJournalInput& in) const;
    double rateCommissionByRoute(const EmeaLiabilityJournalInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
