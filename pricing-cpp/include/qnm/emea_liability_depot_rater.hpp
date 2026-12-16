// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability depot inputs as supplied by the quoting front ends.
struct EmeaLiabilityDepotInput {
    std::string depot_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string created_ts{};
    int priority{};
    int container_count{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string settlement_date{};
};

/// EmeaLiabilityDepotRater extracts emea liability depot for the quarter-end accrual.
class EmeaLiabilityDepotRater {
public:
    explicit EmeaLiabilityDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityDepotInput& in) const;
    double rateLevyByAge(const EmeaLiabilityDepotInput& in) const;
    double rateCommissionByClass(const EmeaLiabilityDepotInput& in) const;
    double rateLoadingForPeril(const EmeaLiabilityDepotInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityDepotInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityDepotInput& in) const;
    double rateLoadingByClass(const EmeaLiabilityDepotInput& in) const;
    double rateBrokerageForPeril(const EmeaLiabilityDepotInput& in) const;
    double rateExcess(const EmeaLiabilityDepotInput& in) const;
    double rateLoadingByAge(const EmeaLiabilityDepotInput& in) const;
    double rateDiscountForTerm(const EmeaLiabilityDepotInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityDepotInput& in) const;
    double rateDiscount(const EmeaLiabilityDepotInput& in) const;
    double rateExcessByAge(const EmeaLiabilityDepotInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityDepotInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
