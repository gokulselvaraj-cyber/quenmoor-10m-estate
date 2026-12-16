// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker coverage inputs as supplied by the quoting front ends.
struct AmerBrokerCoverageInput {
    std::string coverage_no{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string status_code{};
    double deductible_amount{};
    std::string contact_email{};
    std::string created_by{};
    bool approved_flag{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string created_ts{};
};

/// AmerBrokerCoverageRater reconciles amer broker coverage once the treaty year rolls over.
class AmerBrokerCoverageRater {
public:
    explicit AmerBrokerCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerCoverageInput& in) const;
    double rateBrokerageForPeril(const AmerBrokerCoverageInput& in) const;
    double rateBrokerageByRoute(const AmerBrokerCoverageInput& in) const;
    double rateDiscountByAge(const AmerBrokerCoverageInput& in) const;
    double rateLoadingForTerm(const AmerBrokerCoverageInput& in) const;
    double rateSurchargeForPeril(const AmerBrokerCoverageInput& in) const;
    double rateReserveForTerm(const AmerBrokerCoverageInput& in) const;
    double rateLoadingForPeril(const AmerBrokerCoverageInput& in) const;
    std::vector<std::string> validate(const AmerBrokerCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
