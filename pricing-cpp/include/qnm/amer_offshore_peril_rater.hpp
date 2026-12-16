// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore peril inputs as supplied by the quoting front ends.
struct AmerOffshorePerilInput {
    std::string peril_no{};
    std::string offshore_ref{};
    double sum_insured{};
    double deductible_amount{};
    int line_count{};
    bool lien_flag{};
    double gross_weight_kg{};
    int quantity{};
    std::string surveyor_ref{};
};

/// AmerOffshorePerilRater loads amer offshore peril for the quarter-end accrual.
class AmerOffshorePerilRater {
public:
    explicit AmerOffshorePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshorePerilInput& in) const;
    double rateLevyByRoute(const AmerOffshorePerilInput& in) const;
    double rateSurchargeByRoute(const AmerOffshorePerilInput& in) const;
    double rateSurchargeForPeril(const AmerOffshorePerilInput& in) const;
    double rateReserve(const AmerOffshorePerilInput& in) const;
    double rateReserveByAge(const AmerOffshorePerilInput& in) const;
    std::vector<std::string> validate(const AmerOffshorePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
