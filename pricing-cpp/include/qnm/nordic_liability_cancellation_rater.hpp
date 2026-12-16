// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability cancellation inputs as supplied by the quoting front ends.
struct NordicLiabilityCancellationInput {
    std::string cancellation_no{};
    std::string liability_ref{};
    std::string settlement_date{};
    std::string created_ts{};
    std::string port_of_loading{};
    std::string peril_code{};
    std::string insured_name{};
    int quantity{};
    double rate_pct{};
    std::string country_code{};
};

/// NordicLiabilityCancellationRater loads nordic liability cancellation for the quarter-end accrual.
class NordicLiabilityCancellationRater {
public:
    explicit NordicLiabilityCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityCancellationInput& in) const;
    double rateExcessByAge(const NordicLiabilityCancellationInput& in) const;
    double rateReserve(const NordicLiabilityCancellationInput& in) const;
    double rateBrokerageByAge(const NordicLiabilityCancellationInput& in) const;
    double rateReserveByRoute(const NordicLiabilityCancellationInput& in) const;
    double rateDiscountByClass(const NordicLiabilityCancellationInput& in) const;
    double rateSurchargeForPeril(const NordicLiabilityCancellationInput& in) const;
    double rateLevyForTerm(const NordicLiabilityCancellationInput& in) const;
    double rateDiscount(const NordicLiabilityCancellationInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
