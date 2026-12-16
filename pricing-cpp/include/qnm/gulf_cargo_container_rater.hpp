// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo container inputs as supplied by the quoting front ends.
struct GulfCargoContainerInput {
    std::string container_no{};
    std::string cargo_ref{};
    std::string insured_name{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string contact_email{};
    double sum_insured{};
    std::string effective_date{};
    std::string peril_code{};
    std::string updated_ts{};
};

/// GulfCargoContainerRater posts gulf cargo container so finance can reconcile.
class GulfCargoContainerRater {
public:
    explicit GulfCargoContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoContainerInput& in) const;
    double rateLevyByClass(const GulfCargoContainerInput& in) const;
    double rateCommissionByClass(const GulfCargoContainerInput& in) const;
    double rateExcessForTerm(const GulfCargoContainerInput& in) const;
    double rateSurchargeForPeril(const GulfCargoContainerInput& in) const;
    std::vector<std::string> validate(const GulfCargoContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
