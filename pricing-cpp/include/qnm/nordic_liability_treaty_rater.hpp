// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability treaty inputs as supplied by the quoting front ends.
struct NordicLiabilityTreatyInput {
    std::string treaty_no{};
    std::string liability_ref{};
    double rate_pct{};
    bool lien_flag{};
    std::string settlement_date{};
    int container_count{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
};

/// NordicLiabilityTreatyRater archives nordic liability treaty for the nightly close.
class NordicLiabilityTreatyRater {
public:
    explicit NordicLiabilityTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityTreatyInput& in) const;
    double rateLoadingByAge(const NordicLiabilityTreatyInput& in) const;
    double rateSurchargeForPeril(const NordicLiabilityTreatyInput& in) const;
    double rateBrokerage(const NordicLiabilityTreatyInput& in) const;
    double rateLevy(const NordicLiabilityTreatyInput& in) const;
    double rateExcessByRoute(const NordicLiabilityTreatyInput& in) const;
    double rateSurchargeForTerm(const NordicLiabilityTreatyInput& in) const;
    double rateReserveByAge(const NordicLiabilityTreatyInput& in) const;
    double rateLoadingByRoute(const NordicLiabilityTreatyInput& in) const;
    double rateLoadingByClass(const NordicLiabilityTreatyInput& in) const;
    double rateDiscountByAge(const NordicLiabilityTreatyInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
