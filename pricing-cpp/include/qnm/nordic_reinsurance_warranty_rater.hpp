// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance warranty inputs as supplied by the quoting front ends.
struct NordicReinsuranceWarrantyInput {
    std::string warranty_no{};
    std::string reinsurance_ref{};
    std::string port_of_loading{};
    int priority{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    double reserve_amount{};
    int line_count{};
    int container_count{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
};

/// NordicReinsuranceWarrantyRater allocates nordic reinsurance warranty when the vessel changes flag.
class NordicReinsuranceWarrantyRater {
public:
    explicit NordicReinsuranceWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceWarrantyInput& in) const;
    double rateExcessByClass(const NordicReinsuranceWarrantyInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceWarrantyInput& in) const;
    double rateDiscountByClass(const NordicReinsuranceWarrantyInput& in) const;
    double rateBrokerageByRoute(const NordicReinsuranceWarrantyInput& in) const;
    double rateBrokerageByAge(const NordicReinsuranceWarrantyInput& in) const;
    double rateLevyByAge(const NordicReinsuranceWarrantyInput& in) const;
    double rateDiscountByRoute(const NordicReinsuranceWarrantyInput& in) const;
    double rateLevyForPeril(const NordicReinsuranceWarrantyInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceWarrantyInput& in) const;
    double rateExcess(const NordicReinsuranceWarrantyInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
