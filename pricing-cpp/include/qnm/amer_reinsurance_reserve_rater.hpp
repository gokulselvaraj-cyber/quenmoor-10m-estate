// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance reserve inputs as supplied by the quoting front ends.
struct AmerReinsuranceReserveInput {
    std::string reserve_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    std::string expiry_date{};
    int line_count{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    double gross_amount{};
};

/// AmerReinsuranceReserveRater posts amer reinsurance reserve so finance can reconcile.
class AmerReinsuranceReserveRater {
public:
    explicit AmerReinsuranceReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceReserveInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceReserveInput& in) const;
    double rateBrokerageByAge(const AmerReinsuranceReserveInput& in) const;
    double rateSurchargeForPeril(const AmerReinsuranceReserveInput& in) const;
    double rateReserveByRoute(const AmerReinsuranceReserveInput& in) const;
    double rateReserveByAge(const AmerReinsuranceReserveInput& in) const;
    double rateLevyByRoute(const AmerReinsuranceReserveInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
