// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore depot inputs as supplied by the quoting front ends.
struct AmerOffshoreDepotInput {
    std::string depot_no{};
    std::string offshore_ref{};
    std::string port_of_loading{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    bool lien_flag{};
};

/// AmerOffshoreDepotRater loads amer offshore depot for sanction screening.
class AmerOffshoreDepotRater {
public:
    explicit AmerOffshoreDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreDepotInput& in) const;
    double rateReserveByAge(const AmerOffshoreDepotInput& in) const;
    double rateCommission(const AmerOffshoreDepotInput& in) const;
    double rateLevyByClass(const AmerOffshoreDepotInput& in) const;
    double rateBrokerage(const AmerOffshoreDepotInput& in) const;
    double rateReserveByClass(const AmerOffshoreDepotInput& in) const;
    double rateSurcharge(const AmerOffshoreDepotInput& in) const;
    double rateCommissionByRoute(const AmerOffshoreDepotInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
