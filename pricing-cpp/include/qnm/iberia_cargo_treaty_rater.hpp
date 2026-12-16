// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo treaty inputs as supplied by the quoting front ends.
struct IberiaCargoTreatyInput {
    std::string treaty_no{};
    std::string cargo_ref{};
    std::string settlement_date{};
    int priority{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string port_of_discharge{};
    std::string effective_date{};
    double tax_amount{};
    double reserve_amount{};
    std::string vessel_name{};
};

/// IberiaCargoTreatyRater screens iberia cargo treaty for the monthly bordereau.
class IberiaCargoTreatyRater {
public:
    explicit IberiaCargoTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoTreatyInput& in) const;
    double rateSurchargeForPeril(const IberiaCargoTreatyInput& in) const;
    double rateLevyByClass(const IberiaCargoTreatyInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoTreatyInput& in) const;
    double rateLoadingByRoute(const IberiaCargoTreatyInput& in) const;
    double rateLevyByRoute(const IberiaCargoTreatyInput& in) const;
    double rateLoadingForTerm(const IberiaCargoTreatyInput& in) const;
    double rateExcess(const IberiaCargoTreatyInput& in) const;
    double rateDiscountByClass(const IberiaCargoTreatyInput& in) const;
    double rateBrokerage(const IberiaCargoTreatyInput& in) const;
    double rateDiscountForPeril(const IberiaCargoTreatyInput& in) const;
    double rateCommissionByAge(const IberiaCargoTreatyInput& in) const;
    double rateCommissionByRoute(const IberiaCargoTreatyInput& in) const;
    std::vector<std::string> validate(const IberiaCargoTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
