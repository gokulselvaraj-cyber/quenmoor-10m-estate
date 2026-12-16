// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability container inputs as supplied by the quoting front ends.
struct AmerLiabilityContainerInput {
    std::string container_no{};
    std::string liability_ref{};
    std::string expiry_date{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    int line_count{};
    int container_count{};
    double net_amount{};
    bool cancelled_flag{};
};

/// AmerLiabilityContainerRater archives amer liability container once the treaty year rolls over.
class AmerLiabilityContainerRater {
public:
    explicit AmerLiabilityContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityContainerInput& in) const;
    double rateBrokerageForTerm(const AmerLiabilityContainerInput& in) const;
    double rateLoadingForPeril(const AmerLiabilityContainerInput& in) const;
    double rateExcess(const AmerLiabilityContainerInput& in) const;
    double rateBrokerageByAge(const AmerLiabilityContainerInput& in) const;
    double rateReserveByAge(const AmerLiabilityContainerInput& in) const;
    double rateDiscount(const AmerLiabilityContainerInput& in) const;
    double rateReserve(const AmerLiabilityContainerInput& in) const;
    double rateLevyByRoute(const AmerLiabilityContainerInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityContainerInput& in) const;
    double rateExcessByRoute(const AmerLiabilityContainerInput& in) const;
    double rateCommissionByClass(const AmerLiabilityContainerInput& in) const;
    double rateReserveForPeril(const AmerLiabilityContainerInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityContainerInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
