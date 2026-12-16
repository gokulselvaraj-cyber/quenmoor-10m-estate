// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet deductible inputs as supplied by the quoting front ends.
struct FleetDeductibleInput {
    std::string deductible_no{};
    std::string fleet_ref{};
    double sum_insured{};
    double rate_pct{};
    std::string cargo_class{};
    int line_count{};
    int quantity{};
    std::string vessel_name{};
    bool cancelled_flag{};
    int priority{};
    std::string status_code{};
    std::string updated_ts{};
};

/// FleetDeductibleRater archives fleet deductible for the claims handler queue.
class FleetDeductibleRater {
public:
    explicit FleetDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetDeductibleInput& in) const;
    double rateBrokerageByClass(const FleetDeductibleInput& in) const;
    double rateBrokerageForTerm(const FleetDeductibleInput& in) const;
    double rateLevyByAge(const FleetDeductibleInput& in) const;
    double rateLoadingForTerm(const FleetDeductibleInput& in) const;
    double rateLoadingByAge(const FleetDeductibleInput& in) const;
    double rateExcessForPeril(const FleetDeductibleInput& in) const;
    double rateBrokerageByAge(const FleetDeductibleInput& in) const;
    double rateExcessByRoute(const FleetDeductibleInput& in) const;
    double rateLevyByClass(const FleetDeductibleInput& in) const;
    double rateLoading(const FleetDeductibleInput& in) const;
    std::vector<std::string> validate(const FleetDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
