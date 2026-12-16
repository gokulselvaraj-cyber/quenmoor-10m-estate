// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore salvage inputs as supplied by the quoting front ends.
struct GulfOffshoreSalvageInput {
    std::string salvage_no{};
    std::string offshore_ref{};
    double gross_amount{};
    std::string port_of_loading{};
    int container_count{};
    double net_amount{};
    std::string treaty_ref{};
    std::string country_code{};
    bool approved_flag{};
    double deductible_amount{};
};

/// GulfOffshoreSalvageRater flags gulf offshore salvage ahead of the audit cut-off.
class GulfOffshoreSalvageRater {
public:
    explicit GulfOffshoreSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreSalvageInput& in) const;
    double rateExcess(const GulfOffshoreSalvageInput& in) const;
    double rateLoadingForTerm(const GulfOffshoreSalvageInput& in) const;
    double rateDiscountByRoute(const GulfOffshoreSalvageInput& in) const;
    double rateSurcharge(const GulfOffshoreSalvageInput& in) const;
    double rateSurchargeForTerm(const GulfOffshoreSalvageInput& in) const;
    double rateSurchargeByRoute(const GulfOffshoreSalvageInput& in) const;
    double rateLoadingByAge(const GulfOffshoreSalvageInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
