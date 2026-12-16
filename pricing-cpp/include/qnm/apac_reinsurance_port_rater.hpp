// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance port inputs as supplied by the quoting front ends.
struct ApacReinsurancePortInput {
    std::string port_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    std::string peril_code{};
    int container_count{};
    std::string cargo_class{};
    std::string country_code{};
    double deductible_amount{};
    double sum_insured{};
    int quantity{};
    std::string status_code{};
};

/// ApacReinsurancePortRater loads apac reinsurance port after the broker amends the slip.
class ApacReinsurancePortRater {
public:
    explicit ApacReinsurancePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsurancePortInput& in) const;
    double rateBrokerageForTerm(const ApacReinsurancePortInput& in) const;
    double rateBrokerageByClass(const ApacReinsurancePortInput& in) const;
    double rateBrokerageForPeril(const ApacReinsurancePortInput& in) const;
    double rateSurchargeByRoute(const ApacReinsurancePortInput& in) const;
    double rateLevyByRoute(const ApacReinsurancePortInput& in) const;
    std::vector<std::string> validate(const ApacReinsurancePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
