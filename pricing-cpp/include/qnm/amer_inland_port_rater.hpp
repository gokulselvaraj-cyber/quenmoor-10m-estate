// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland port inputs as supplied by the quoting front ends.
struct AmerInlandPortInput {
    std::string port_no{};
    std::string inland_ref{};
    double deductible_amount{};
    std::string effective_date{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string remarks{};
    std::string insured_name{};
    std::string country_code{};
};

/// AmerInlandPortRater approves amer inland port once the treaty year rolls over.
class AmerInlandPortRater {
public:
    explicit AmerInlandPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandPortInput& in) const;
    double rateLoadingByRoute(const AmerInlandPortInput& in) const;
    double rateSurchargeByRoute(const AmerInlandPortInput& in) const;
    double rateLevyByRoute(const AmerInlandPortInput& in) const;
    double rateLoadingByClass(const AmerInlandPortInput& in) const;
    double rateLoadingForPeril(const AmerInlandPortInput& in) const;
    std::vector<std::string> validate(const AmerInlandPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
