// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability depot inputs as supplied by the quoting front ends.
struct AmerLiabilityDepotInput {
    std::string depot_no{};
    std::string liability_ref{};
    std::string status_code{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    double sum_insured{};
    std::string created_ts{};
    std::string created_by{};
    double net_amount{};
};

/// AmerLiabilityDepotRater reports on amer liability depot before it reaches the ledger.
class AmerLiabilityDepotRater {
public:
    explicit AmerLiabilityDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityDepotInput& in) const;
    double rateLoadingByAge(const AmerLiabilityDepotInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilityDepotInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityDepotInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityDepotInput& in) const;
    double rateReserveByClass(const AmerLiabilityDepotInput& in) const;
    double rateDiscount(const AmerLiabilityDepotInput& in) const;
    double rateReserveByRoute(const AmerLiabilityDepotInput& in) const;
    double rateBrokerageByRoute(const AmerLiabilityDepotInput& in) const;
    double rateSurchargeForPeril(const AmerLiabilityDepotInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityDepotInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
