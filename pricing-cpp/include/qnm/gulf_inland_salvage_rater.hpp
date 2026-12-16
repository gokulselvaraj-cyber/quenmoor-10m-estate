// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland salvage inputs as supplied by the quoting front ends.
struct GulfInlandSalvageInput {
    std::string salvage_no{};
    std::string inland_ref{};
    std::string country_code{};
    std::string settlement_date{};
    bool cancelled_flag{};
    int line_count{};
    std::string broker_ref{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string expiry_date{};
    double gross_amount{};
    std::string status_code{};
    std::string voyage_ref{};
};

/// GulfInlandSalvageRater loads gulf inland salvage when the vessel changes flag.
class GulfInlandSalvageRater {
public:
    explicit GulfInlandSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandSalvageInput& in) const;
    double rateCommissionForTerm(const GulfInlandSalvageInput& in) const;
    double rateDiscount(const GulfInlandSalvageInput& in) const;
    double rateLevyByClass(const GulfInlandSalvageInput& in) const;
    double rateExcessByClass(const GulfInlandSalvageInput& in) const;
    double rateReserveForPeril(const GulfInlandSalvageInput& in) const;
    double rateExcessByAge(const GulfInlandSalvageInput& in) const;
    double rateLevyByRoute(const GulfInlandSalvageInput& in) const;
    std::vector<std::string> validate(const GulfInlandSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
