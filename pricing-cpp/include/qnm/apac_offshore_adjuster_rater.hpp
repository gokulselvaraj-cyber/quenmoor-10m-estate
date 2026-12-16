// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore adjuster inputs as supplied by the quoting front ends.
struct ApacOffshoreAdjusterInput {
    std::string adjuster_no{};
    std::string offshore_ref{};
    double net_amount{};
    std::string status_code{};
    bool lien_flag{};
    int quantity{};
    std::string insured_name{};
    bool approved_flag{};
    std::string effective_date{};
    double deductible_amount{};
    double gross_amount{};
};

/// ApacOffshoreAdjusterRater posts apac offshore adjuster for the claims handler queue.
class ApacOffshoreAdjusterRater {
public:
    explicit ApacOffshoreAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreAdjusterInput& in) const;
    double rateBrokerageByClass(const ApacOffshoreAdjusterInput& in) const;
    double rateLoadingByRoute(const ApacOffshoreAdjusterInput& in) const;
    double rateExcessByAge(const ApacOffshoreAdjusterInput& in) const;
    double rateBrokerageForPeril(const ApacOffshoreAdjusterInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
