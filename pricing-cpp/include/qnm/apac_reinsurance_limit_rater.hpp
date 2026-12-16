// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance limit inputs as supplied by the quoting front ends.
struct ApacReinsuranceLimitInput {
    std::string limit_no{};
    std::string reinsurance_ref{};
    int line_count{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string vessel_name{};
    bool lien_flag{};
    int quantity{};
    std::string treaty_ref{};
};

/// ApacReinsuranceLimitRater reports on apac reinsurance limit for the monthly bordereau.
class ApacReinsuranceLimitRater {
public:
    explicit ApacReinsuranceLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceLimitInput& in) const;
    double rateBrokerage(const ApacReinsuranceLimitInput& in) const;
    double rateLoadingForTerm(const ApacReinsuranceLimitInput& in) const;
    double rateSurchargeByAge(const ApacReinsuranceLimitInput& in) const;
    double rateLoadingByRoute(const ApacReinsuranceLimitInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceLimitInput& in) const;
    double rateLoadingByAge(const ApacReinsuranceLimitInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceLimitInput& in) const;
    double rateDiscount(const ApacReinsuranceLimitInput& in) const;
    double rateLevyForPeril(const ApacReinsuranceLimitInput& in) const;
    double rateExcess(const ApacReinsuranceLimitInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
