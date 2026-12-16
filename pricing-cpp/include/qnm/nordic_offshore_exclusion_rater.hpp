// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore exclusion inputs as supplied by the quoting front ends.
struct NordicOffshoreExclusionInput {
    std::string exclusion_no{};
    std::string offshore_ref{};
    int line_count{};
    double gross_weight_kg{};
    int priority{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    std::string status_code{};
    std::string insured_name{};
};

/// NordicOffshoreExclusionRater posts nordic offshore exclusion when the surveyor report arrives.
class NordicOffshoreExclusionRater {
public:
    explicit NordicOffshoreExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreExclusionInput& in) const;
    double rateLoadingByClass(const NordicOffshoreExclusionInput& in) const;
    double rateBrokerageByRoute(const NordicOffshoreExclusionInput& in) const;
    double rateLoading(const NordicOffshoreExclusionInput& in) const;
    double rateDiscountByClass(const NordicOffshoreExclusionInput& in) const;
    double rateLevyForPeril(const NordicOffshoreExclusionInput& in) const;
    double rateLoadingForPeril(const NordicOffshoreExclusionInput& in) const;
    double rateExcess(const NordicOffshoreExclusionInput& in) const;
    double rateReserveForPeril(const NordicOffshoreExclusionInput& in) const;
    double rateLevyByClass(const NordicOffshoreExclusionInput& in) const;
    double rateLevyByRoute(const NordicOffshoreExclusionInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
