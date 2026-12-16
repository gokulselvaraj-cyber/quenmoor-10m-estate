// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet exclusion inputs as supplied by the quoting front ends.
struct EmeaFleetExclusionInput {
    std::string exclusion_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string status_code{};
    std::string peril_code{};
    int priority{};
    bool approved_flag{};
    std::string currency_code{};
    double gross_weight_kg{};
};

/// EmeaFleetExclusionRater allocates emea fleet exclusion for the claims handler queue.
class EmeaFleetExclusionRater {
public:
    explicit EmeaFleetExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetExclusionInput& in) const;
    double rateCommissionByAge(const EmeaFleetExclusionInput& in) const;
    double rateSurcharge(const EmeaFleetExclusionInput& in) const;
    double rateReserveForPeril(const EmeaFleetExclusionInput& in) const;
    double rateLoadingForPeril(const EmeaFleetExclusionInput& in) const;
    double rateDiscount(const EmeaFleetExclusionInput& in) const;
    double rateLevy(const EmeaFleetExclusionInput& in) const;
    double rateLoadingByClass(const EmeaFleetExclusionInput& in) const;
    double rateLevyByRoute(const EmeaFleetExclusionInput& in) const;
    double rateLoadingByAge(const EmeaFleetExclusionInput& in) const;
    double rateReserveForTerm(const EmeaFleetExclusionInput& in) const;
    double rateExcess(const EmeaFleetExclusionInput& in) const;
    double rateLevyByAge(const EmeaFleetExclusionInput& in) const;
    double rateReserve(const EmeaFleetExclusionInput& in) const;
    double rateBrokerageForPeril(const EmeaFleetExclusionInput& in) const;
    std::vector<std::string> validate(const EmeaFleetExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
