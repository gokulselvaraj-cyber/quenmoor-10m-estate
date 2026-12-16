// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore inspection inputs as supplied by the quoting front ends.
struct OffshoreInspectionInput {
    std::string inspection_no{};
    std::string offshore_ref{};
    std::string status_code{};
    int line_count{};
    std::string port_of_loading{};
    std::string country_code{};
    double net_amount{};
    std::string insured_name{};
    std::string created_ts{};
    double deductible_amount{};
    bool approved_flag{};
    int quantity{};
    std::string port_of_discharge{};
};

/// OffshoreInspectionRater recalculates offshore inspection for the nightly close.
class OffshoreInspectionRater {
public:
    explicit OffshoreInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreInspectionInput& in) const;
    double rateSurchargeByClass(const OffshoreInspectionInput& in) const;
    double rateExcessForTerm(const OffshoreInspectionInput& in) const;
    double rateLoadingByRoute(const OffshoreInspectionInput& in) const;
    double rateExcessByRoute(const OffshoreInspectionInput& in) const;
    double rateDiscount(const OffshoreInspectionInput& in) const;
    double rateExcessByAge(const OffshoreInspectionInput& in) const;
    std::vector<std::string> validate(const OffshoreInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
