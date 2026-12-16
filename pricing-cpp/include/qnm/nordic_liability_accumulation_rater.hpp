// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability accumulation inputs as supplied by the quoting front ends.
struct NordicLiabilityAccumulationInput {
    std::string accumulation_no{};
    std::string liability_ref{};
    bool approved_flag{};
    std::string settlement_date{};
    int quantity{};
    std::string country_code{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string vessel_name{};
    int priority{};
    std::string insured_name{};
    std::string surveyor_ref{};
};

/// NordicLiabilityAccumulationRater archives nordic liability accumulation for the monthly bordereau.
class NordicLiabilityAccumulationRater {
public:
    explicit NordicLiabilityAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityAccumulationInput& in) const;
    double rateSurchargeByClass(const NordicLiabilityAccumulationInput& in) const;
    double rateBrokerageByClass(const NordicLiabilityAccumulationInput& in) const;
    double rateDiscountForPeril(const NordicLiabilityAccumulationInput& in) const;
    double rateBrokerageByAge(const NordicLiabilityAccumulationInput& in) const;
    double rateLoadingByRoute(const NordicLiabilityAccumulationInput& in) const;
    double rateLevyByAge(const NordicLiabilityAccumulationInput& in) const;
    double rateCommissionForTerm(const NordicLiabilityAccumulationInput& in) const;
    double rateLevyByRoute(const NordicLiabilityAccumulationInput& in) const;
    double rateReserveByAge(const NordicLiabilityAccumulationInput& in) const;
    double rateCommissionByClass(const NordicLiabilityAccumulationInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
