// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability cancellation inputs as supplied by the quoting front ends.
struct GulfLiabilityCancellationInput {
    std::string cancellation_no{};
    std::string liability_ref{};
    std::string insured_name{};
    double reserve_amount{};
    std::string currency_code{};
    std::string broker_ref{};
    double gross_amount{};
    std::string effective_date{};
    int priority{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string contact_email{};
    int container_count{};
    std::string cargo_class{};
};

/// GulfLiabilityCancellationRater reconciles gulf liability cancellation when the vessel changes flag.
class GulfLiabilityCancellationRater {
public:
    explicit GulfLiabilityCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityCancellationInput& in) const;
    double rateSurchargeByAge(const GulfLiabilityCancellationInput& in) const;
    double rateDiscountForPeril(const GulfLiabilityCancellationInput& in) const;
    double rateBrokerageForTerm(const GulfLiabilityCancellationInput& in) const;
    double rateLevyByRoute(const GulfLiabilityCancellationInput& in) const;
    double rateLoadingByClass(const GulfLiabilityCancellationInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
