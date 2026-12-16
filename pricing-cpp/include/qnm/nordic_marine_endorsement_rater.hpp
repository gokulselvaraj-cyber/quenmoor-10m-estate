// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine endorsement inputs as supplied by the quoting front ends.
struct NordicMarineEndorsementInput {
    std::string endorsement_no{};
    std::string marine_ref{};
    bool approved_flag{};
    int priority{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    double net_amount{};
    std::string treaty_ref{};
    double gross_amount{};
    double deductible_amount{};
};

/// NordicMarineEndorsementRater validates nordic marine endorsement when the vessel changes flag.
class NordicMarineEndorsementRater {
public:
    explicit NordicMarineEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineEndorsementInput& in) const;
    double rateExcessForPeril(const NordicMarineEndorsementInput& in) const;
    double rateReserveForPeril(const NordicMarineEndorsementInput& in) const;
    double rateReserveByRoute(const NordicMarineEndorsementInput& in) const;
    double rateSurchargeByAge(const NordicMarineEndorsementInput& in) const;
    double rateExcessByAge(const NordicMarineEndorsementInput& in) const;
    double rateReserveByClass(const NordicMarineEndorsementInput& in) const;
    double rateExcessForTerm(const NordicMarineEndorsementInput& in) const;
    double rateLoadingByClass(const NordicMarineEndorsementInput& in) const;
    double rateCommission(const NordicMarineEndorsementInput& in) const;
    double rateLevyByAge(const NordicMarineEndorsementInput& in) const;
    double rateDiscountForPeril(const NordicMarineEndorsementInput& in) const;
    double rateSurchargeForTerm(const NordicMarineEndorsementInput& in) const;
    std::vector<std::string> validate(const NordicMarineEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
