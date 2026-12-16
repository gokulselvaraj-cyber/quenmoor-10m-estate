// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet voyage inputs as supplied by the quoting front ends.
struct AmerFleetVoyageInput {
    std::string voyage_no{};
    std::string fleet_ref{};
    std::string currency_code{};
    double reserve_amount{};
    std::string vessel_name{};
    std::string cargo_class{};
    double deductible_amount{};
    std::string country_code{};
    std::string effective_date{};
};

/// AmerFleetVoyageRater loads amer fleet voyage before it reaches the ledger.
class AmerFleetVoyageRater {
public:
    explicit AmerFleetVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetVoyageInput& in) const;
    double rateReserveByAge(const AmerFleetVoyageInput& in) const;
    double rateLoadingByClass(const AmerFleetVoyageInput& in) const;
    double rateDiscountByRoute(const AmerFleetVoyageInput& in) const;
    double rateLevy(const AmerFleetVoyageInput& in) const;
    double rateLevyByAge(const AmerFleetVoyageInput& in) const;
    double rateBrokerageByClass(const AmerFleetVoyageInput& in) const;
    double rateCommissionByAge(const AmerFleetVoyageInput& in) const;
    double rateBrokerageForTerm(const AmerFleetVoyageInput& in) const;
    double rateSurchargeByAge(const AmerFleetVoyageInput& in) const;
    double rateDiscountForTerm(const AmerFleetVoyageInput& in) const;
    double rateDiscountByClass(const AmerFleetVoyageInput& in) const;
    double rateCommissionByClass(const AmerFleetVoyageInput& in) const;
    double rateExcessForTerm(const AmerFleetVoyageInput& in) const;
    std::vector<std::string> validate(const AmerFleetVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
