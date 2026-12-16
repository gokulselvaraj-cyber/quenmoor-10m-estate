// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker allocation inputs as supplied by the quoting front ends.
struct IberiaBrokerAllocationInput {
    std::string allocation_no{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    int line_count{};
    std::string vessel_name{};
    std::string expiry_date{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string created_by{};
    double gross_weight_kg{};
};

/// IberiaBrokerAllocationRater allocates iberia broker allocation when the vessel changes flag.
class IberiaBrokerAllocationRater {
public:
    explicit IberiaBrokerAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerAllocationInput& in) const;
    double rateExcessByRoute(const IberiaBrokerAllocationInput& in) const;
    double rateDiscountByAge(const IberiaBrokerAllocationInput& in) const;
    double rateLoadingForTerm(const IberiaBrokerAllocationInput& in) const;
    double rateBrokerageByAge(const IberiaBrokerAllocationInput& in) const;
    double rateBrokerageForTerm(const IberiaBrokerAllocationInput& in) const;
    double rateLevyByRoute(const IberiaBrokerAllocationInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
