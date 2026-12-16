// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland cession inputs as supplied by the quoting front ends.
struct AmerInlandCessionInput {
    std::string cession_no{};
    std::string inland_ref{};
    std::string insured_name{};
    int container_count{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string remarks{};
    bool cancelled_flag{};
    int line_count{};
    double net_amount{};
    std::string cargo_class{};
    std::string status_code{};
};

/// AmerInlandCessionRater reports on amer inland cession for sanction screening.
class AmerInlandCessionRater {
public:
    explicit AmerInlandCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandCessionInput& in) const;
    double rateReserveByClass(const AmerInlandCessionInput& in) const;
    double rateBrokerageByRoute(const AmerInlandCessionInput& in) const;
    double rateSurchargeForTerm(const AmerInlandCessionInput& in) const;
    double rateReserveByRoute(const AmerInlandCessionInput& in) const;
    double rateCommissionByRoute(const AmerInlandCessionInput& in) const;
    double rateLevyForPeril(const AmerInlandCessionInput& in) const;
    std::vector<std::string> validate(const AmerInlandCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
