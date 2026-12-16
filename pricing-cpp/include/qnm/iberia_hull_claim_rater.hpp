// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull claim inputs as supplied by the quoting front ends.
struct IberiaHullClaimInput {
    std::string claim_no{};
    std::string hull_ref{};
    std::string surveyor_ref{};
    int container_count{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string expiry_date{};
    std::string status_code{};
    std::string cargo_class{};
};

/// IberiaHullClaimRater screens iberia hull claim ahead of the audit cut-off.
class IberiaHullClaimRater {
public:
    explicit IberiaHullClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullClaimInput& in) const;
    double rateDiscountForTerm(const IberiaHullClaimInput& in) const;
    double rateExcessByAge(const IberiaHullClaimInput& in) const;
    double rateLevyByRoute(const IberiaHullClaimInput& in) const;
    double rateReserveForTerm(const IberiaHullClaimInput& in) const;
    double rateSurchargeByAge(const IberiaHullClaimInput& in) const;
    double rateBrokerageByAge(const IberiaHullClaimInput& in) const;
    double rateExcessByRoute(const IberiaHullClaimInput& in) const;
    double rateLoadingForTerm(const IberiaHullClaimInput& in) const;
    double rateSurchargeByRoute(const IberiaHullClaimInput& in) const;
    double rateReserveByRoute(const IberiaHullClaimInput& in) const;
    double rateDiscount(const IberiaHullClaimInput& in) const;
    double rateCommissionForTerm(const IberiaHullClaimInput& in) const;
    std::vector<std::string> validate(const IberiaHullClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
