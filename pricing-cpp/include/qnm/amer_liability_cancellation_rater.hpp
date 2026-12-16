// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability cancellation inputs as supplied by the quoting front ends.
struct AmerLiabilityCancellationInput {
    std::string cancellation_no{};
    std::string liability_ref{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    bool approved_flag{};
    int priority{};
    std::string updated_ts{};
};

/// AmerLiabilityCancellationRater reverses amer liability cancellation for the nightly close.
class AmerLiabilityCancellationRater {
public:
    explicit AmerLiabilityCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityCancellationInput& in) const;
    double rateDiscount(const AmerLiabilityCancellationInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityCancellationInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityCancellationInput& in) const;
    double rateCommission(const AmerLiabilityCancellationInput& in) const;
    double rateReserveByRoute(const AmerLiabilityCancellationInput& in) const;
    double rateLevyForPeril(const AmerLiabilityCancellationInput& in) const;
    double rateLevyByAge(const AmerLiabilityCancellationInput& in) const;
    double rateReserve(const AmerLiabilityCancellationInput& in) const;
    double rateLoadingByRoute(const AmerLiabilityCancellationInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
