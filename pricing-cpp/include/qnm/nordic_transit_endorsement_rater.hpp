// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit endorsement inputs as supplied by the quoting front ends.
struct NordicTransitEndorsementInput {
    std::string endorsement_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string effective_date{};
    double gross_amount{};
    bool lien_flag{};
    std::string remarks{};
    double sum_insured{};
};

/// NordicTransitEndorsementRater reverses nordic transit endorsement once the treaty year rolls over.
class NordicTransitEndorsementRater {
public:
    explicit NordicTransitEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitEndorsementInput& in) const;
    double rateLoadingForPeril(const NordicTransitEndorsementInput& in) const;
    double rateSurcharge(const NordicTransitEndorsementInput& in) const;
    double rateBrokerageByClass(const NordicTransitEndorsementInput& in) const;
    double rateLevyByClass(const NordicTransitEndorsementInput& in) const;
    double rateBrokerageByRoute(const NordicTransitEndorsementInput& in) const;
    double rateSurchargeForTerm(const NordicTransitEndorsementInput& in) const;
    double rateLevy(const NordicTransitEndorsementInput& in) const;
    double rateCommissionForPeril(const NordicTransitEndorsementInput& in) const;
    double rateDiscountByAge(const NordicTransitEndorsementInput& in) const;
    std::vector<std::string> validate(const NordicTransitEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
