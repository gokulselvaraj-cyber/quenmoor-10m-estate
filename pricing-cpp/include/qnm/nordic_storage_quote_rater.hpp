// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage quote inputs as supplied by the quoting front ends.
struct NordicStorageQuoteInput {
    std::string quote_no{};
    std::string storage_ref{};
    double sum_insured{};
    std::string currency_code{};
    std::string effective_date{};
    std::string vessel_name{};
    std::string port_of_loading{};
    bool approved_flag{};
    int container_count{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string voyage_ref{};
    int quantity{};
};

/// NordicStorageQuoteRater validates nordic storage quote before it reaches the ledger.
class NordicStorageQuoteRater {
public:
    explicit NordicStorageQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageQuoteInput& in) const;
    double rateSurchargeByClass(const NordicStorageQuoteInput& in) const;
    double rateLevyForTerm(const NordicStorageQuoteInput& in) const;
    double rateBrokerageByClass(const NordicStorageQuoteInput& in) const;
    double rateCommissionByAge(const NordicStorageQuoteInput& in) const;
    double rateLoadingForTerm(const NordicStorageQuoteInput& in) const;
    std::vector<std::string> validate(const NordicStorageQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
