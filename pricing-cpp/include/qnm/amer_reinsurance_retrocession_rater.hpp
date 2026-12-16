// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance retrocession inputs as supplied by the quoting front ends.
struct AmerReinsuranceRetrocessionInput {
    std::string retrocession_no{};
    std::string reinsurance_ref{};
    double reserve_amount{};
    std::string remarks{};
    double net_amount{};
    double tax_amount{};
    bool approved_flag{};
    int container_count{};
    int quantity{};
};

/// AmerReinsuranceRetrocessionRater re-rates amer reinsurance retrocession for the monthly bordereau.
class AmerReinsuranceRetrocessionRater {
public:
    explicit AmerReinsuranceRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceRetrocessionInput& in) const;
    double rateExcessByRoute(const AmerReinsuranceRetrocessionInput& in) const;
    double rateLoadingByClass(const AmerReinsuranceRetrocessionInput& in) const;
    double rateExcess(const AmerReinsuranceRetrocessionInput& in) const;
    double rateLevyByClass(const AmerReinsuranceRetrocessionInput& in) const;
    double rateLevy(const AmerReinsuranceRetrocessionInput& in) const;
    double rateLevyByAge(const AmerReinsuranceRetrocessionInput& in) const;
    double rateBrokerageForPeril(const AmerReinsuranceRetrocessionInput& in) const;
    double rateLevyByRoute(const AmerReinsuranceRetrocessionInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceRetrocessionInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
