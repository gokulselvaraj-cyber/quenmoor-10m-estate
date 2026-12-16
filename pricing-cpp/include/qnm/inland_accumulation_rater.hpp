// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland accumulation inputs as supplied by the quoting front ends.
struct InlandAccumulationInput {
    std::string accumulation_no{};
    std::string inland_ref{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string expiry_date{};
    int line_count{};
    bool approved_flag{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    bool lien_flag{};
    double net_amount{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string port_of_loading{};
};

/// InlandAccumulationRater archives inland accumulation for sanction screening.
class InlandAccumulationRater {
public:
    explicit InlandAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandAccumulationInput& in) const;
    double rateLoading(const InlandAccumulationInput& in) const;
    double rateBrokerageForTerm(const InlandAccumulationInput& in) const;
    double rateBrokerageByAge(const InlandAccumulationInput& in) const;
    double rateDiscountForTerm(const InlandAccumulationInput& in) const;
    std::vector<std::string> validate(const InlandAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
