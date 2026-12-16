// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability journal inputs as supplied by the quoting front ends.
struct LiabilityJournalInput {
    std::string journal_no{};
    std::string liability_ref{};
    std::string expiry_date{};
    std::string vessel_name{};
    double net_amount{};
    std::string contact_email{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    double deductible_amount{};
};

/// LiabilityJournalRater extracts liability journal for the claims handler queue.
class LiabilityJournalRater {
public:
    explicit LiabilityJournalRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityJournalInput& in) const;
    double rateDiscount(const LiabilityJournalInput& in) const;
    double rateLevy(const LiabilityJournalInput& in) const;
    double rateSurcharge(const LiabilityJournalInput& in) const;
    double rateLoadingByClass(const LiabilityJournalInput& in) const;
    double rateDiscountByClass(const LiabilityJournalInput& in) const;
    double rateCommissionByClass(const LiabilityJournalInput& in) const;
    double rateBrokerage(const LiabilityJournalInput& in) const;
    double rateReserveByRoute(const LiabilityJournalInput& in) const;
    double rateSurchargeByClass(const LiabilityJournalInput& in) const;
    double rateCommissionByRoute(const LiabilityJournalInput& in) const;
    double rateBrokerageByClass(const LiabilityJournalInput& in) const;
    std::vector<std::string> validate(const LiabilityJournalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
