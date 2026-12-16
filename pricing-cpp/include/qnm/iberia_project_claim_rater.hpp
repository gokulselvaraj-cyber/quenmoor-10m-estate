// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project claim inputs as supplied by the quoting front ends.
struct IberiaProjectClaimInput {
    std::string claim_no{};
    std::string project_ref{};
    std::string status_code{};
    int container_count{};
    std::string country_code{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    double deductible_amount{};
};

/// IberiaProjectClaimRater reconciles iberia project claim before it reaches the ledger.
class IberiaProjectClaimRater {
public:
    explicit IberiaProjectClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectClaimInput& in) const;
    double rateBrokerageForTerm(const IberiaProjectClaimInput& in) const;
    double rateLevyByRoute(const IberiaProjectClaimInput& in) const;
    double rateExcessByAge(const IberiaProjectClaimInput& in) const;
    double rateCommission(const IberiaProjectClaimInput& in) const;
    double rateReserveForTerm(const IberiaProjectClaimInput& in) const;
    double rateDiscount(const IberiaProjectClaimInput& in) const;
    double rateReserveByAge(const IberiaProjectClaimInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectClaimInput& in) const;
    double rateExcessByClass(const IberiaProjectClaimInput& in) const;
    double rateLoadingByAge(const IberiaProjectClaimInput& in) const;
    double rateReserveForPeril(const IberiaProjectClaimInput& in) const;
    double rateLoadingForTerm(const IberiaProjectClaimInput& in) const;
    double rateLevyByClass(const IberiaProjectClaimInput& in) const;
    std::vector<std::string> validate(const IberiaProjectClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
