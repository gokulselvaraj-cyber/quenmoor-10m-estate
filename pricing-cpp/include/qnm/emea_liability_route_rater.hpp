// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability route inputs as supplied by the quoting front ends.
struct EmeaLiabilityRouteInput {
    std::string route_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string created_ts{};
    double deductible_amount{};
    int line_count{};
    std::string effective_date{};
    double reserve_amount{};
};

/// EmeaLiabilityRouteRater loads emea liability route before it reaches the ledger.
class EmeaLiabilityRouteRater {
public:
    explicit EmeaLiabilityRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityRouteInput& in) const;
    double rateSurcharge(const EmeaLiabilityRouteInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityRouteInput& in) const;
    double rateBrokerageByAge(const EmeaLiabilityRouteInput& in) const;
    double rateExcess(const EmeaLiabilityRouteInput& in) const;
    double rateDiscountByRoute(const EmeaLiabilityRouteInput& in) const;
    double rateDiscount(const EmeaLiabilityRouteInput& in) const;
    double rateExcessForPeril(const EmeaLiabilityRouteInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityRouteInput& in) const;
    double rateBrokerageForPeril(const EmeaLiabilityRouteInput& in) const;
    double rateLevyByRoute(const EmeaLiabilityRouteInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityRouteInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
