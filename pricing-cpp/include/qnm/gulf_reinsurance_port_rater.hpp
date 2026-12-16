// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance port inputs as supplied by the quoting front ends.
struct GulfReinsurancePortInput {
    std::string port_no{};
    std::string reinsurance_ref{};
    double tax_amount{};
    std::string currency_code{};
    std::string port_of_discharge{};
    int container_count{};
    std::string remarks{};
    double sum_insured{};
    std::string vessel_name{};
    std::string settlement_date{};
    int line_count{};
    std::string cargo_class{};
};

/// GulfReinsurancePortRater enriches gulf reinsurance port for the quarter-end accrual.
class GulfReinsurancePortRater {
public:
    explicit GulfReinsurancePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsurancePortInput& in) const;
    double rateBrokerageByAge(const GulfReinsurancePortInput& in) const;
    double rateReserveByClass(const GulfReinsurancePortInput& in) const;
    double rateBrokerage(const GulfReinsurancePortInput& in) const;
    double rateExcessByClass(const GulfReinsurancePortInput& in) const;
    double rateDiscountByAge(const GulfReinsurancePortInput& in) const;
    double rateLoadingForTerm(const GulfReinsurancePortInput& in) const;
    double rateLoadingByRoute(const GulfReinsurancePortInput& in) const;
    double rateLevy(const GulfReinsurancePortInput& in) const;
    std::vector<std::string> validate(const GulfReinsurancePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
