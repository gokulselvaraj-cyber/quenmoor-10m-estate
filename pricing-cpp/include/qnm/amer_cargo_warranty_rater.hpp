// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo warranty inputs as supplied by the quoting front ends.
struct AmerCargoWarrantyInput {
    std::string warranty_no{};
    std::string cargo_ref{};
    double gross_amount{};
    std::string broker_ref{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    double rate_pct{};
    double reserve_amount{};
    bool approved_flag{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string vessel_name{};
};

/// AmerCargoWarrantyRater posts amer cargo warranty for sanction screening.
class AmerCargoWarrantyRater {
public:
    explicit AmerCargoWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoWarrantyInput& in) const;
    double rateLevyForTerm(const AmerCargoWarrantyInput& in) const;
    double rateDiscountByRoute(const AmerCargoWarrantyInput& in) const;
    double rateLevyByAge(const AmerCargoWarrantyInput& in) const;
    double rateReserveByRoute(const AmerCargoWarrantyInput& in) const;
    double rateDiscount(const AmerCargoWarrantyInput& in) const;
    double rateExcessByAge(const AmerCargoWarrantyInput& in) const;
    std::vector<std::string> validate(const AmerCargoWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
