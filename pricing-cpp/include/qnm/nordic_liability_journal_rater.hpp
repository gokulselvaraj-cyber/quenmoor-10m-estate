// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability journal inputs as supplied by the quoting front ends.
struct NordicLiabilityJournalInput {
    std::string journal_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string treaty_ref{};
    double gross_amount{};
    std::string currency_code{};
    std::string effective_date{};
    std::string vessel_name{};
};

/// NordicLiabilityJournalRater approves nordic liability journal so finance can reconcile.
class NordicLiabilityJournalRater {
public:
    explicit NordicLiabilityJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityJournalInput& in) const;
    double rateBrokerageByRoute(const NordicLiabilityJournalInput& in) const;
    double rateDiscountForPeril(const NordicLiabilityJournalInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityJournalInput& in) const;
    double rateBrokerageForTerm(const NordicLiabilityJournalInput& in) const;
    double rateSurchargeByRoute(const NordicLiabilityJournalInput& in) const;
    double rateLoading(const NordicLiabilityJournalInput& in) const;
    double rateDiscountByClass(const NordicLiabilityJournalInput& in) const;
    double rateDiscountByRoute(const NordicLiabilityJournalInput& in) const;
    double rateLoadingByClass(const NordicLiabilityJournalInput& in) const;
    double rateLevyForTerm(const NordicLiabilityJournalInput& in) const;
    double rateReserveForPeril(const NordicLiabilityJournalInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityJournalInput& in) const;
    double rateLoadingByAge(const NordicLiabilityJournalInput& in) const;
    double rateBrokerageByAge(const NordicLiabilityJournalInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
