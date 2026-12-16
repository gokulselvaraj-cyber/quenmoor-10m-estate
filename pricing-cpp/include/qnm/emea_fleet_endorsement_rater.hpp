// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet endorsement inputs as supplied by the quoting front ends.
struct EmeaFleetEndorsementInput {
    std::string endorsement_no{};
    std::string fleet_ref{};
    int priority{};
    std::string created_ts{};
    std::string effective_date{};
    std::string vessel_name{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string contact_email{};
    double net_amount{};
    std::string broker_ref{};
};

/// EmeaFleetEndorsementRater allocates emea fleet endorsement before it reaches the ledger.
class EmeaFleetEndorsementRater {
public:
    explicit EmeaFleetEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetEndorsementInput& in) const;
    double rateDiscountByRoute(const EmeaFleetEndorsementInput& in) const;
    double rateReserve(const EmeaFleetEndorsementInput& in) const;
    double rateLoadingForTerm(const EmeaFleetEndorsementInput& in) const;
    double rateSurchargeForTerm(const EmeaFleetEndorsementInput& in) const;
    double rateDiscountForTerm(const EmeaFleetEndorsementInput& in) const;
    double rateExcessForPeril(const EmeaFleetEndorsementInput& in) const;
    double rateExcessByRoute(const EmeaFleetEndorsementInput& in) const;
    double rateLoadingByRoute(const EmeaFleetEndorsementInput& in) const;
    double rateBrokerageForPeril(const EmeaFleetEndorsementInput& in) const;
    double rateBrokerageByAge(const EmeaFleetEndorsementInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetEndorsementInput& in) const;
    std::vector<std::string> validate(const EmeaFleetEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
