// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore treaty inputs as supplied by the quoting front ends.
struct NordicOffshoreTreatyInput {
    std::string treaty_no{};
    std::string offshore_ref{};
    int container_count{};
    bool lien_flag{};
    double rate_pct{};
    double reserve_amount{};
    std::string currency_code{};
    std::string insured_name{};
    std::string updated_ts{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string voyage_ref{};
};

/// NordicOffshoreTreatyRater loads nordic offshore treaty for the nightly close.
class NordicOffshoreTreatyRater {
public:
    explicit NordicOffshoreTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreTreatyInput& in) const;
    double rateDiscountByAge(const NordicOffshoreTreatyInput& in) const;
    double rateBrokerageByAge(const NordicOffshoreTreatyInput& in) const;
    double rateSurchargeByRoute(const NordicOffshoreTreatyInput& in) const;
    double rateLoadingByClass(const NordicOffshoreTreatyInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
