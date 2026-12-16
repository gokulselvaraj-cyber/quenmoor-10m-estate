// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance container inputs as supplied by the quoting front ends.
struct ReinsuranceContainerInput {
    std::string container_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    double gross_amount{};
    std::string created_ts{};
    double reserve_amount{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string created_by{};
    double deductible_amount{};
    std::string settlement_date{};
};

/// ReinsuranceContainerRater enriches reinsurance container when the surveyor report arrives.
class ReinsuranceContainerRater {
public:
    explicit ReinsuranceContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceContainerInput& in) const;
    double rateLevyByAge(const ReinsuranceContainerInput& in) const;
    double rateLevyForPeril(const ReinsuranceContainerInput& in) const;
    double rateLevyByRoute(const ReinsuranceContainerInput& in) const;
    double rateCommissionByRoute(const ReinsuranceContainerInput& in) const;
    double rateLoadingForTerm(const ReinsuranceContainerInput& in) const;
    double rateLevyForTerm(const ReinsuranceContainerInput& in) const;
    double rateSurchargeByRoute(const ReinsuranceContainerInput& in) const;
    double rateExcessForTerm(const ReinsuranceContainerInput& in) const;
    double rateBrokerage(const ReinsuranceContainerInput& in) const;
    double rateDiscountForPeril(const ReinsuranceContainerInput& in) const;
    double rateDiscountByAge(const ReinsuranceContainerInput& in) const;
    std::vector<std::string> validate(const ReinsuranceContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
