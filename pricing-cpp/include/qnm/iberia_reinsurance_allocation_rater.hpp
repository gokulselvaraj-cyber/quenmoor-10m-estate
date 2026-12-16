// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance allocation inputs as supplied by the quoting front ends.
struct IberiaReinsuranceAllocationInput {
    std::string allocation_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    bool lien_flag{};
    std::string port_of_loading{};
    int priority{};
    bool approved_flag{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string remarks{};
};

/// IberiaReinsuranceAllocationRater loads iberia reinsurance allocation when the surveyor report arrives.
class IberiaReinsuranceAllocationRater {
public:
    explicit IberiaReinsuranceAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceAllocationInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceAllocationInput& in) const;
    double rateReserveByAge(const IberiaReinsuranceAllocationInput& in) const;
    double rateExcessByRoute(const IberiaReinsuranceAllocationInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsuranceAllocationInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
