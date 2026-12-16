// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability premium inputs as supplied by the quoting front ends.
struct IberiaLiabilityPremiumInput {
    std::string premium_no{};
    std::string liability_ref{};
    std::string effective_date{};
    int priority{};
    bool approved_flag{};
    double rate_pct{};
    bool lien_flag{};
    std::string insured_name{};
    std::string currency_code{};
    double sum_insured{};
    std::string settlement_date{};
};

/// IberiaLiabilityPremiumRater recalculates iberia liability premium when the vessel changes flag.
class IberiaLiabilityPremiumRater {
public:
    explicit IberiaLiabilityPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityPremiumInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityPremiumInput& in) const;
    double rateReserveByClass(const IberiaLiabilityPremiumInput& in) const;
    double rateSurchargeForTerm(const IberiaLiabilityPremiumInput& in) const;
    double rateCommissionByRoute(const IberiaLiabilityPremiumInput& in) const;
    double rateLevyForPeril(const IberiaLiabilityPremiumInput& in) const;
    double rateExcessForTerm(const IberiaLiabilityPremiumInput& in) const;
    double rateReserve(const IberiaLiabilityPremiumInput& in) const;
    double rateSurcharge(const IberiaLiabilityPremiumInput& in) const;
    double rateSurchargeByAge(const IberiaLiabilityPremiumInput& in) const;
    double rateLevy(const IberiaLiabilityPremiumInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
