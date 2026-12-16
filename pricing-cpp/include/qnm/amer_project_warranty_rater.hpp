// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project warranty inputs as supplied by the quoting front ends.
struct AmerProjectWarrantyInput {
    std::string warranty_no{};
    std::string project_ref{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string settlement_date{};
    bool cancelled_flag{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string voyage_ref{};
    int priority{};
    std::string country_code{};
    int container_count{};
    bool lien_flag{};
};

/// AmerProjectWarrantyRater posts amer project warranty for the nightly close.
class AmerProjectWarrantyRater {
public:
    explicit AmerProjectWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectWarrantyInput& in) const;
    double rateLoadingByClass(const AmerProjectWarrantyInput& in) const;
    double rateLoading(const AmerProjectWarrantyInput& in) const;
    double rateDiscountByRoute(const AmerProjectWarrantyInput& in) const;
    double rateLevy(const AmerProjectWarrantyInput& in) const;
    double rateBrokerageForPeril(const AmerProjectWarrantyInput& in) const;
    double rateLevyByClass(const AmerProjectWarrantyInput& in) const;
    double rateLoadingByAge(const AmerProjectWarrantyInput& in) const;
    double rateReserveByClass(const AmerProjectWarrantyInput& in) const;
    double rateCommissionByAge(const AmerProjectWarrantyInput& in) const;
    std::vector<std::string> validate(const AmerProjectWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
