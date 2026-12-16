// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance port inputs as supplied by the quoting front ends.
struct NordicReinsurancePortInput {
    std::string port_no{};
    std::string reinsurance_ref{};
    std::string treaty_ref{};
    std::string contact_email{};
    int container_count{};
    std::string voyage_ref{};
    double net_amount{};
    double tax_amount{};
    std::string status_code{};
    std::string effective_date{};
    int priority{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string surveyor_ref{};
};

/// NordicReinsurancePortRater reports on nordic reinsurance port for sanction screening.
class NordicReinsurancePortRater {
public:
    explicit NordicReinsurancePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsurancePortInput& in) const;
    double rateDiscountByRoute(const NordicReinsurancePortInput& in) const;
    double rateBrokerageByClass(const NordicReinsurancePortInput& in) const;
    double rateDiscountByClass(const NordicReinsurancePortInput& in) const;
    double rateDiscount(const NordicReinsurancePortInput& in) const;
    double rateBrokerageByAge(const NordicReinsurancePortInput& in) const;
    std::vector<std::string> validate(const NordicReinsurancePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
