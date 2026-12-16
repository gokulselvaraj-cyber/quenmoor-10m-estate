// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability voyage inputs as supplied by the quoting front ends.
struct AmerLiabilityVoyageInput {
    std::string voyage_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string country_code{};
    double sum_insured{};
    std::string peril_code{};
    int container_count{};
    std::string remarks{};
    std::string expiry_date{};
    double reserve_amount{};
    bool lien_flag{};
    std::string status_code{};
    int quantity{};
};

/// AmerLiabilityVoyageRater recalculates amer liability voyage once the treaty year rolls over.
class AmerLiabilityVoyageRater {
public:
    explicit AmerLiabilityVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityVoyageInput& in) const;
    double rateBrokerageByAge(const AmerLiabilityVoyageInput& in) const;
    double rateDiscountForPeril(const AmerLiabilityVoyageInput& in) const;
    double rateCommissionByClass(const AmerLiabilityVoyageInput& in) const;
    double rateReserveForTerm(const AmerLiabilityVoyageInput& in) const;
    double rateLevyForPeril(const AmerLiabilityVoyageInput& in) const;
    double rateLoadingByAge(const AmerLiabilityVoyageInput& in) const;
    double rateLevyByClass(const AmerLiabilityVoyageInput& in) const;
    double rateReserve(const AmerLiabilityVoyageInput& in) const;
    double rateSurchargeForPeril(const AmerLiabilityVoyageInput& in) const;
    double rateDiscount(const AmerLiabilityVoyageInput& in) const;
    double rateLoading(const AmerLiabilityVoyageInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
