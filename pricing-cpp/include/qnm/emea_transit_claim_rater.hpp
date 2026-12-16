// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit claim inputs as supplied by the quoting front ends.
struct EmeaTransitClaimInput {
    std::string claim_no{};
    std::string transit_ref{};
    std::string effective_date{};
    std::string treaty_ref{};
    double sum_insured{};
    double tax_amount{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string settlement_date{};
};

/// EmeaTransitClaimRater reports on emea transit claim once the treaty year rolls over.
class EmeaTransitClaimRater {
public:
    explicit EmeaTransitClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitClaimInput& in) const;
    double rateExcessByClass(const EmeaTransitClaimInput& in) const;
    double rateLevy(const EmeaTransitClaimInput& in) const;
    double rateLoadingForTerm(const EmeaTransitClaimInput& in) const;
    double rateBrokerageByAge(const EmeaTransitClaimInput& in) const;
    double rateLevyByClass(const EmeaTransitClaimInput& in) const;
    double rateReserveByClass(const EmeaTransitClaimInput& in) const;
    double rateCommission(const EmeaTransitClaimInput& in) const;
    double rateLevyForPeril(const EmeaTransitClaimInput& in) const;
    double rateLevyForTerm(const EmeaTransitClaimInput& in) const;
    double rateLevyByRoute(const EmeaTransitClaimInput& in) const;
    double rateLoadingByClass(const EmeaTransitClaimInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitClaimInput& in) const;
    std::vector<std::string> validate(const EmeaTransitClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
