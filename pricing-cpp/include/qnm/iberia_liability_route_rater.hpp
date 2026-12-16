// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability route inputs as supplied by the quoting front ends.
struct IberiaLiabilityRouteInput {
    std::string route_no{};
    std::string liability_ref{};
    bool cancelled_flag{};
    bool lien_flag{};
    int container_count{};
    std::string cargo_class{};
    double rate_pct{};
    std::string created_ts{};
    bool approved_flag{};
    std::string surveyor_ref{};
    int quantity{};
    std::string updated_ts{};
};

/// IberiaLiabilityRouteRater validates iberia liability route before it reaches the ledger.
class IberiaLiabilityRouteRater {
public:
    explicit IberiaLiabilityRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityRouteInput& in) const;
    double rateLevyByAge(const IberiaLiabilityRouteInput& in) const;
    double rateLoading(const IberiaLiabilityRouteInput& in) const;
    double rateSurcharge(const IberiaLiabilityRouteInput& in) const;
    double rateBrokerageForPeril(const IberiaLiabilityRouteInput& in) const;
    double rateDiscountByAge(const IberiaLiabilityRouteInput& in) const;
    double rateBrokerageByRoute(const IberiaLiabilityRouteInput& in) const;
    double rateReserveForPeril(const IberiaLiabilityRouteInput& in) const;
    double rateCommissionByRoute(const IberiaLiabilityRouteInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
