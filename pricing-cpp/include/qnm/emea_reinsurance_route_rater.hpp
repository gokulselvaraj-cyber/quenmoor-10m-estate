// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance route inputs as supplied by the quoting front ends.
struct EmeaReinsuranceRouteInput {
    std::string route_no{};
    std::string reinsurance_ref{};
    std::string settlement_date{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string effective_date{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string status_code{};
    int container_count{};
    bool approved_flag{};
    std::string contact_email{};
    bool lien_flag{};
};

/// EmeaReinsuranceRouteRater re-rates emea reinsurance route before it reaches the ledger.
class EmeaReinsuranceRouteRater {
public:
    explicit EmeaReinsuranceRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceRouteInput& in) const;
    double rateReserve(const EmeaReinsuranceRouteInput& in) const;
    double rateExcessForTerm(const EmeaReinsuranceRouteInput& in) const;
    double rateReserveByAge(const EmeaReinsuranceRouteInput& in) const;
    double rateSurchargeByRoute(const EmeaReinsuranceRouteInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceRouteInput& in) const;
    double rateCommission(const EmeaReinsuranceRouteInput& in) const;
    double rateSurchargeForPeril(const EmeaReinsuranceRouteInput& in) const;
    double rateLoadingByClass(const EmeaReinsuranceRouteInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceRouteInput& in) const;
    double rateBrokerageByAge(const EmeaReinsuranceRouteInput& in) const;
    double rateDiscountForTerm(const EmeaReinsuranceRouteInput& in) const;
    double rateCommissionByClass(const EmeaReinsuranceRouteInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
