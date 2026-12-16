// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland peril inputs as supplied by the quoting front ends.
struct NordicInlandPerilInput {
    std::string peril_no{};
    std::string inland_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
    int line_count{};
    std::string created_ts{};
    std::string expiry_date{};
    double rate_pct{};
    std::string status_code{};
    std::string peril_code{};
    double net_amount{};
    std::string insured_name{};
    std::string port_of_loading{};
};

/// NordicInlandPerilRater screens nordic inland peril for the claims handler queue.
class NordicInlandPerilRater {
public:
    explicit NordicInlandPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandPerilInput& in) const;
    double rateDiscountForPeril(const NordicInlandPerilInput& in) const;
    double rateReserve(const NordicInlandPerilInput& in) const;
    double rateSurchargeByClass(const NordicInlandPerilInput& in) const;
    double rateBrokerage(const NordicInlandPerilInput& in) const;
    double rateReserveByRoute(const NordicInlandPerilInput& in) const;
    double rateReserveByAge(const NordicInlandPerilInput& in) const;
    double rateLevyForTerm(const NordicInlandPerilInput& in) const;
    double rateDiscountForTerm(const NordicInlandPerilInput& in) const;
    std::vector<std::string> validate(const NordicInlandPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
