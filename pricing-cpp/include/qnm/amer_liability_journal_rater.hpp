// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability journal inputs as supplied by the quoting front ends.
struct AmerLiabilityJournalInput {
    std::string journal_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    int quantity{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string peril_code{};
    int priority{};
    std::string currency_code{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string status_code{};
    int container_count{};
};

/// AmerLiabilityJournalRater posts amer liability journal for the nightly close.
class AmerLiabilityJournalRater {
public:
    explicit AmerLiabilityJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityJournalInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityJournalInput& in) const;
    double rateReserve(const AmerLiabilityJournalInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilityJournalInput& in) const;
    double rateBrokerage(const AmerLiabilityJournalInput& in) const;
    double rateDiscountForPeril(const AmerLiabilityJournalInput& in) const;
    double rateReserveByClass(const AmerLiabilityJournalInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
