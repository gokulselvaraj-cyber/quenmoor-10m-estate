// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability exposure inputs as supplied by the quoting front ends.
struct AmerLiabilityExposureInput {
    std::string exposure_no{};
    std::string liability_ref{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    double gross_amount{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string settlement_date{};
};

/// AmerLiabilityExposureRater loads amer liability exposure before it reaches the ledger.
class AmerLiabilityExposureRater {
public:
    explicit AmerLiabilityExposureRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityExposureInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityExposureInput& in) const;
    double rateBrokerageByRoute(const AmerLiabilityExposureInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityExposureInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityExposureInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityExposureInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
