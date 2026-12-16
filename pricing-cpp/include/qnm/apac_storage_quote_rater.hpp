// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage quote inputs as supplied by the quoting front ends.
struct ApacStorageQuoteInput {
    std::string quote_no{};
    std::string storage_ref{};
    std::string cargo_class{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string created_by{};
    int quantity{};
    std::string surveyor_ref{};
    int priority{};
    std::string expiry_date{};
    double tax_amount{};
    std::string currency_code{};
    double sum_insured{};
};

/// ApacStorageQuoteRater screens apac storage quote for sanction screening.
class ApacStorageQuoteRater {
public:
    explicit ApacStorageQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageQuoteInput& in) const;
    double rateReserve(const ApacStorageQuoteInput& in) const;
    double rateLevyForTerm(const ApacStorageQuoteInput& in) const;
    double rateLoadingByClass(const ApacStorageQuoteInput& in) const;
    double rateReserveForTerm(const ApacStorageQuoteInput& in) const;
    double rateCommissionByRoute(const ApacStorageQuoteInput& in) const;
    double rateSurchargeByAge(const ApacStorageQuoteInput& in) const;
    double rateSurchargeForTerm(const ApacStorageQuoteInput& in) const;
    double rateLevyForPeril(const ApacStorageQuoteInput& in) const;
    double rateLoadingForTerm(const ApacStorageQuoteInput& in) const;
    double rateReserveByRoute(const ApacStorageQuoteInput& in) const;
    double rateSurchargeByRoute(const ApacStorageQuoteInput& in) const;
    double rateBrokerageByRoute(const ApacStorageQuoteInput& in) const;
    double rateReserveByAge(const ApacStorageQuoteInput& in) const;
    double rateDiscountForPeril(const ApacStorageQuoteInput& in) const;
    std::vector<std::string> validate(const ApacStorageQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
