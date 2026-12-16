// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project claim inputs as supplied by the quoting front ends.
struct NordicProjectClaimInput {
    std::string claim_no{};
    std::string project_ref{};
    double tax_amount{};
    std::string updated_ts{};
    std::string remarks{};
    std::string created_ts{};
    double reserve_amount{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string contact_email{};
};

/// NordicProjectClaimRater re-rates nordic project claim for the claims handler queue.
class NordicProjectClaimRater {
public:
    explicit NordicProjectClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectClaimInput& in) const;
    double rateExcessByRoute(const NordicProjectClaimInput& in) const;
    double rateLevyByClass(const NordicProjectClaimInput& in) const;
    double rateExcessByAge(const NordicProjectClaimInput& in) const;
    double rateBrokerageByAge(const NordicProjectClaimInput& in) const;
    double rateReserveByClass(const NordicProjectClaimInput& in) const;
    double rateLoadingByClass(const NordicProjectClaimInput& in) const;
    double rateCommissionForTerm(const NordicProjectClaimInput& in) const;
    double rateCommissionByAge(const NordicProjectClaimInput& in) const;
    double rateReserveByAge(const NordicProjectClaimInput& in) const;
    double rateCommissionByRoute(const NordicProjectClaimInput& in) const;
    double rateReserve(const NordicProjectClaimInput& in) const;
    double rateLevyForTerm(const NordicProjectClaimInput& in) const;
    double rateLevyByRoute(const NordicProjectClaimInput& in) const;
    double rateExcessForPeril(const NordicProjectClaimInput& in) const;
    std::vector<std::string> validate(const NordicProjectClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
