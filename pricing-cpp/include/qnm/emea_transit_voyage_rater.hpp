// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit voyage inputs as supplied by the quoting front ends.
struct EmeaTransitVoyageInput {
    std::string voyage_no{};
    std::string transit_ref{};
    std::string insured_name{};
    double rate_pct{};
    std::string voyage_ref{};
    int quantity{};
    double tax_amount{};
    bool approved_flag{};
    double net_amount{};
    std::string status_code{};
    std::string currency_code{};
    int container_count{};
    std::string surveyor_ref{};
};

/// EmeaTransitVoyageRater flags emea transit voyage so finance can reconcile.
class EmeaTransitVoyageRater {
public:
    explicit EmeaTransitVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitVoyageInput& in) const;
    double rateSurchargeForTerm(const EmeaTransitVoyageInput& in) const;
    double rateExcessByRoute(const EmeaTransitVoyageInput& in) const;
    double rateDiscountByClass(const EmeaTransitVoyageInput& in) const;
    double rateReserveForPeril(const EmeaTransitVoyageInput& in) const;
    double rateLevyForTerm(const EmeaTransitVoyageInput& in) const;
    double rateReserveForTerm(const EmeaTransitVoyageInput& in) const;
    double rateSurchargeForPeril(const EmeaTransitVoyageInput& in) const;
    double rateLevyByClass(const EmeaTransitVoyageInput& in) const;
    double rateCommissionByRoute(const EmeaTransitVoyageInput& in) const;
    double rateExcessByAge(const EmeaTransitVoyageInput& in) const;
    double rateReserveByClass(const EmeaTransitVoyageInput& in) const;
    double rateLoading(const EmeaTransitVoyageInput& in) const;
    double rateLoadingByClass(const EmeaTransitVoyageInput& in) const;
    std::vector<std::string> validate(const EmeaTransitVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
