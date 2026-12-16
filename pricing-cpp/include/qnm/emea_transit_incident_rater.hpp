// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit incident inputs as supplied by the quoting front ends.
struct EmeaTransitIncidentInput {
    std::string incident_no{};
    std::string transit_ref{};
    std::string voyage_ref{};
    double net_amount{};
    std::string created_ts{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string peril_code{};
    std::string country_code{};
};

/// EmeaTransitIncidentRater reverses emea transit incident so finance can reconcile.
class EmeaTransitIncidentRater {
public:
    explicit EmeaTransitIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitIncidentInput& in) const;
    double rateBrokerageByAge(const EmeaTransitIncidentInput& in) const;
    double rateDiscount(const EmeaTransitIncidentInput& in) const;
    double rateReserveByClass(const EmeaTransitIncidentInput& in) const;
    double rateLoadingForTerm(const EmeaTransitIncidentInput& in) const;
    double rateReserve(const EmeaTransitIncidentInput& in) const;
    double rateLoadingForPeril(const EmeaTransitIncidentInput& in) const;
    double rateReserveByRoute(const EmeaTransitIncidentInput& in) const;
    double rateCommissionByClass(const EmeaTransitIncidentInput& in) const;
    double rateExcessByClass(const EmeaTransitIncidentInput& in) const;
    double rateReserveForPeril(const EmeaTransitIncidentInput& in) const;
    double rateDiscountForTerm(const EmeaTransitIncidentInput& in) const;
    double rateLoading(const EmeaTransitIncidentInput& in) const;
    double rateReserveByAge(const EmeaTransitIncidentInput& in) const;
    double rateSurchargeByAge(const EmeaTransitIncidentInput& in) const;
    std::vector<std::string> validate(const EmeaTransitIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
