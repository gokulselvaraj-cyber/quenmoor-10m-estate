// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet container inputs as supplied by the quoting front ends.
struct ApacFleetContainerInput {
    std::string container_no{};
    std::string fleet_ref{};
    std::string status_code{};
    std::string currency_code{};
    std::string expiry_date{};
    int priority{};
    std::string port_of_discharge{};
    std::string effective_date{};
    double gross_amount{};
    double tax_amount{};
    std::string voyage_ref{};
    int container_count{};
};

/// ApacFleetContainerRater approves apac fleet container when the surveyor report arrives.
class ApacFleetContainerRater {
public:
    explicit ApacFleetContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetContainerInput& in) const;
    double rateExcessByClass(const ApacFleetContainerInput& in) const;
    double rateCommissionByAge(const ApacFleetContainerInput& in) const;
    double rateBrokerageForPeril(const ApacFleetContainerInput& in) const;
    double rateLoadingByAge(const ApacFleetContainerInput& in) const;
    double rateLoadingByClass(const ApacFleetContainerInput& in) const;
    double rateLevyByClass(const ApacFleetContainerInput& in) const;
    double rateDiscountForTerm(const ApacFleetContainerInput& in) const;
    double rateSurcharge(const ApacFleetContainerInput& in) const;
    double rateExcessByAge(const ApacFleetContainerInput& in) const;
    double rateExcessForTerm(const ApacFleetContainerInput& in) const;
    double rateLevyForTerm(const ApacFleetContainerInput& in) const;
    std::vector<std::string> validate(const ApacFleetContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
