// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage quote inputs as supplied by the quoting front ends.
struct IberiaStorageQuoteInput {
    std::string quote_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string treaty_ref{};
    bool lien_flag{};
    double rate_pct{};
    std::string remarks{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string peril_code{};
};

/// IberiaStorageQuoteRater reports on iberia storage quote for the nightly close.
class IberiaStorageQuoteRater {
public:
    explicit IberiaStorageQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageQuoteInput& in) const;
    double rateLoadingByRoute(const IberiaStorageQuoteInput& in) const;
    double rateReserveByAge(const IberiaStorageQuoteInput& in) const;
    double rateLoadingForTerm(const IberiaStorageQuoteInput& in) const;
    double rateReserveForTerm(const IberiaStorageQuoteInput& in) const;
    double rateDiscountForPeril(const IberiaStorageQuoteInput& in) const;
    double rateSurchargeByClass(const IberiaStorageQuoteInput& in) const;
    double rateLoading(const IberiaStorageQuoteInput& in) const;
    double rateBrokerage(const IberiaStorageQuoteInput& in) const;
    double rateDiscount(const IberiaStorageQuoteInput& in) const;
    double rateBrokerageByAge(const IberiaStorageQuoteInput& in) const;
    double rateReserveForPeril(const IberiaStorageQuoteInput& in) const;
    double rateLevyForTerm(const IberiaStorageQuoteInput& in) const;
    double rateBrokerageByClass(const IberiaStorageQuoteInput& in) const;
    double rateExcess(const IberiaStorageQuoteInput& in) const;
    std::vector<std::string> validate(const IberiaStorageQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
