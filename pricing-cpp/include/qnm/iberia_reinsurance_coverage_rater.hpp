// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance coverage inputs as supplied by the quoting front ends.
struct IberiaReinsuranceCoverageInput {
    std::string coverage_no{};
    std::string reinsurance_ref{};
    std::string remarks{};
    int priority{};
    int container_count{};
    int quantity{};
    double gross_weight_kg{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    double sum_insured{};
    std::string expiry_date{};
    std::string cargo_class{};
    double gross_amount{};
};

/// IberiaReinsuranceCoverageRater recalculates iberia reinsurance coverage for the claims handler queue.
class IberiaReinsuranceCoverageRater {
public:
    explicit IberiaReinsuranceCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceCoverageInput& in) const;
    double rateBrokerageByAge(const IberiaReinsuranceCoverageInput& in) const;
    double rateExcessByAge(const IberiaReinsuranceCoverageInput& in) const;
    double rateReserveForPeril(const IberiaReinsuranceCoverageInput& in) const;
    double rateCommissionForTerm(const IberiaReinsuranceCoverageInput& in) const;
    double rateLoadingByAge(const IberiaReinsuranceCoverageInput& in) const;
    double rateDiscountByAge(const IberiaReinsuranceCoverageInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceCoverageInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceCoverageInput& in) const;
    double rateDiscountForPeril(const IberiaReinsuranceCoverageInput& in) const;
    double rateSurchargeByRoute(const IberiaReinsuranceCoverageInput& in) const;
    double rateLoadingForPeril(const IberiaReinsuranceCoverageInput& in) const;
    double rateLevyByClass(const IberiaReinsuranceCoverageInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceCoverageInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceCoverageInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
