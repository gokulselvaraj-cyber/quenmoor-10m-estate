// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage quote inputs as supplied by the quoting front ends.
struct GulfStorageQuoteInput {
    std::string quote_no{};
    std::string storage_ref{};
    std::string created_by{};
    double rate_pct{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string currency_code{};
    std::string cargo_class{};
    std::string remarks{};
    int container_count{};
    std::string vessel_name{};
    double sum_insured{};
};

/// GulfStorageQuoteRater recalculates gulf storage quote for sanction screening.
class GulfStorageQuoteRater {
public:
    explicit GulfStorageQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageQuoteInput& in) const;
    double rateLevyByAge(const GulfStorageQuoteInput& in) const;
    double rateBrokerage(const GulfStorageQuoteInput& in) const;
    double rateExcessForTerm(const GulfStorageQuoteInput& in) const;
    double rateLevy(const GulfStorageQuoteInput& in) const;
    double rateSurchargeForTerm(const GulfStorageQuoteInput& in) const;
    double rateSurchargeByRoute(const GulfStorageQuoteInput& in) const;
    double rateSurchargeByClass(const GulfStorageQuoteInput& in) const;
    double rateDiscount(const GulfStorageQuoteInput& in) const;
    double rateLevyByRoute(const GulfStorageQuoteInput& in) const;
    double rateBrokerageForPeril(const GulfStorageQuoteInput& in) const;
    double rateCommissionForPeril(const GulfStorageQuoteInput& in) const;
    double rateBrokerageByClass(const GulfStorageQuoteInput& in) const;
    std::vector<std::string> validate(const GulfStorageQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
