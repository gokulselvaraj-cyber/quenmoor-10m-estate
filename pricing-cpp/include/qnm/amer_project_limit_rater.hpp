// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project limit inputs as supplied by the quoting front ends.
struct AmerProjectLimitInput {
    std::string limit_no{};
    std::string project_ref{};
    bool approved_flag{};
    double tax_amount{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string remarks{};
    std::string country_code{};
    std::string status_code{};
    int priority{};
    double gross_amount{};
    double net_amount{};
    std::string expiry_date{};
};

/// AmerProjectLimitRater loads amer project limit when the surveyor report arrives.
class AmerProjectLimitRater {
public:
    explicit AmerProjectLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectLimitInput& in) const;
    double rateSurchargeForTerm(const AmerProjectLimitInput& in) const;
    double rateLevyByAge(const AmerProjectLimitInput& in) const;
    double rateCommissionForPeril(const AmerProjectLimitInput& in) const;
    double rateBrokerageByClass(const AmerProjectLimitInput& in) const;
    double rateSurchargeByClass(const AmerProjectLimitInput& in) const;
    double rateExcessForTerm(const AmerProjectLimitInput& in) const;
    double rateLevyForPeril(const AmerProjectLimitInput& in) const;
    double rateReserveByClass(const AmerProjectLimitInput& in) const;
    double rateExcessByRoute(const AmerProjectLimitInput& in) const;
    std::vector<std::string> validate(const AmerProjectLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
