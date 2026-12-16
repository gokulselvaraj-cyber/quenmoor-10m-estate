// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance warranty inputs as supplied by the quoting front ends.
struct AmerReinsuranceWarrantyInput {
    std::string warranty_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    std::string peril_code{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string remarks{};
    double reserve_amount{};
    double gross_amount{};
};

/// AmerReinsuranceWarrantyRater reverses amer reinsurance warranty once the treaty year rolls over.
class AmerReinsuranceWarrantyRater {
public:
    explicit AmerReinsuranceWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceWarrantyInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceWarrantyInput& in) const;
    double rateBrokerageForPeril(const AmerReinsuranceWarrantyInput& in) const;
    double rateBrokerageByAge(const AmerReinsuranceWarrantyInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceWarrantyInput& in) const;
    double rateLevyForPeril(const AmerReinsuranceWarrantyInput& in) const;
    double rateLoadingByRoute(const AmerReinsuranceWarrantyInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
