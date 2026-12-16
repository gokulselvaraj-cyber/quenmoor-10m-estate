// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance vessel inputs as supplied by the quoting front ends.
struct ApacReinsuranceVesselInput {
    std::string vessel_no{};
    std::string reinsurance_ref{};
    int quantity{};
    double sum_insured{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    int line_count{};
    double net_amount{};
    double reserve_amount{};
};

/// ApacReinsuranceVesselRater reconciles apac reinsurance vessel for the quarter-end accrual.
class ApacReinsuranceVesselRater {
public:
    explicit ApacReinsuranceVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceVesselInput& in) const;
    double rateCommissionByAge(const ApacReinsuranceVesselInput& in) const;
    double rateLoadingForPeril(const ApacReinsuranceVesselInput& in) const;
    double rateLoading(const ApacReinsuranceVesselInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceVesselInput& in) const;
    double rateDiscountByClass(const ApacReinsuranceVesselInput& in) const;
    double rateExcessForTerm(const ApacReinsuranceVesselInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
