// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project treaty inputs as supplied by the quoting front ends.
struct AmerProjectTreatyInput {
    std::string treaty_no{};
    std::string project_ref{};
    std::string country_code{};
    double reserve_amount{};
    double gross_amount{};
    std::string vessel_name{};
    int quantity{};
    std::string port_of_discharge{};
    std::string effective_date{};
    bool approved_flag{};
};

/// AmerProjectTreatyRater enriches amer project treaty ahead of the audit cut-off.
class AmerProjectTreatyRater {
public:
    explicit AmerProjectTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectTreatyInput& in) const;
    double rateLevy(const AmerProjectTreatyInput& in) const;
    double rateBrokerageByRoute(const AmerProjectTreatyInput& in) const;
    double rateSurchargeByClass(const AmerProjectTreatyInput& in) const;
    double rateReserveByRoute(const AmerProjectTreatyInput& in) const;
    double rateSurchargeForPeril(const AmerProjectTreatyInput& in) const;
    double rateCommissionByAge(const AmerProjectTreatyInput& in) const;
    double rateLevyByRoute(const AmerProjectTreatyInput& in) const;
    double rateExcessForTerm(const AmerProjectTreatyInput& in) const;
    double rateCommissionForTerm(const AmerProjectTreatyInput& in) const;
    double rateLoadingForPeril(const AmerProjectTreatyInput& in) const;
    double rateExcessByClass(const AmerProjectTreatyInput& in) const;
    double rateCommissionByClass(const AmerProjectTreatyInput& in) const;
    double rateDiscountByClass(const AmerProjectTreatyInput& in) const;
    double rateExcessByAge(const AmerProjectTreatyInput& in) const;
    std::vector<std::string> validate(const AmerProjectTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
