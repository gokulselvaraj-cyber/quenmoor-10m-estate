// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore quote inputs as supplied by the quoting front ends.
struct EmeaOffshoreQuoteInput {
    std::string quote_no{};
    std::string offshore_ref{};
    std::string currency_code{};
    int quantity{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    double sum_insured{};
    double rate_pct{};
    std::string insured_name{};
    std::string expiry_date{};
    double gross_amount{};
};

/// EmeaOffshoreQuoteRater reconciles emea offshore quote once the treaty year rolls over.
class EmeaOffshoreQuoteRater {
public:
    explicit EmeaOffshoreQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreQuoteInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreQuoteInput& in) const;
    double rateLevyForPeril(const EmeaOffshoreQuoteInput& in) const;
    double rateCommissionByClass(const EmeaOffshoreQuoteInput& in) const;
    double rateLoadingByClass(const EmeaOffshoreQuoteInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreQuoteInput& in) const;
    double rateSurchargeForPeril(const EmeaOffshoreQuoteInput& in) const;
    double rateCommission(const EmeaOffshoreQuoteInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
