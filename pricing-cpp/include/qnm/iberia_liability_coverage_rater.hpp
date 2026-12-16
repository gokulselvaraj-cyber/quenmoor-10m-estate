// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability coverage inputs as supplied by the quoting front ends.
struct IberiaLiabilityCoverageInput {
    std::string coverage_no{};
    std::string liability_ref{};
    std::string created_ts{};
    double reserve_amount{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    int quantity{};
    std::string country_code{};
    std::string broker_ref{};
    bool cancelled_flag{};
    bool approved_flag{};
};

/// IberiaLiabilityCoverageRater loads iberia liability coverage when the surveyor report arrives.
class IberiaLiabilityCoverageRater {
public:
    explicit IberiaLiabilityCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityCoverageInput& in) const;
    double rateCommission(const IberiaLiabilityCoverageInput& in) const;
    double rateBrokerageByAge(const IberiaLiabilityCoverageInput& in) const;
    double rateCommissionForTerm(const IberiaLiabilityCoverageInput& in) const;
    double rateLoadingForTerm(const IberiaLiabilityCoverageInput& in) const;
    double rateCommissionForPeril(const IberiaLiabilityCoverageInput& in) const;
    double rateDiscount(const IberiaLiabilityCoverageInput& in) const;
    double rateExcessByAge(const IberiaLiabilityCoverageInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityCoverageInput& in) const;
    double rateLevyForTerm(const IberiaLiabilityCoverageInput& in) const;
    double rateReserveForPeril(const IberiaLiabilityCoverageInput& in) const;
    double rateReserveForTerm(const IberiaLiabilityCoverageInput& in) const;
    double rateSurchargeForTerm(const IberiaLiabilityCoverageInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
