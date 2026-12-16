// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance container inputs as supplied by the quoting front ends.
struct NordicReinsuranceContainerInput {
    std::string container_no{};
    std::string reinsurance_ref{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string port_of_discharge{};
    bool approved_flag{};
    double rate_pct{};
    std::string cargo_class{};
    double sum_insured{};
    double gross_amount{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string created_by{};
};

/// NordicReinsuranceContainerRater extracts nordic reinsurance container for the claims handler queue.
class NordicReinsuranceContainerRater {
public:
    explicit NordicReinsuranceContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceContainerInput& in) const;
    double rateExcessForTerm(const NordicReinsuranceContainerInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceContainerInput& in) const;
    double rateLevyForPeril(const NordicReinsuranceContainerInput& in) const;
    double rateDiscountByRoute(const NordicReinsuranceContainerInput& in) const;
    double rateReserveByAge(const NordicReinsuranceContainerInput& in) const;
    double rateDiscount(const NordicReinsuranceContainerInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
