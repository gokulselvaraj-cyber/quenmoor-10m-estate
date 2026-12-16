// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project premium inputs as supplied by the quoting front ends.
struct NordicProjectPremiumInput {
    std::string premium_no{};
    std::string project_ref{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string expiry_date{};
    std::string remarks{};
    std::string effective_date{};
    double rate_pct{};
    std::string created_ts{};
    std::string updated_ts{};
    std::string insured_name{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string created_by{};
};

/// NordicProjectPremiumRater archives nordic project premium before it reaches the ledger.
class NordicProjectPremiumRater {
public:
    explicit NordicProjectPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectPremiumInput& in) const;
    double rateLevyByAge(const NordicProjectPremiumInput& in) const;
    double rateLoadingByClass(const NordicProjectPremiumInput& in) const;
    double rateLoadingByAge(const NordicProjectPremiumInput& in) const;
    double rateExcessForPeril(const NordicProjectPremiumInput& in) const;
    double rateLoadingByRoute(const NordicProjectPremiumInput& in) const;
    double rateDiscountForPeril(const NordicProjectPremiumInput& in) const;
    std::vector<std::string> validate(const NordicProjectPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
