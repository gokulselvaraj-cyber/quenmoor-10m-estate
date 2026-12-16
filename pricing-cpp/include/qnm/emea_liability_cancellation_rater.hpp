// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability cancellation inputs as supplied by the quoting front ends.
struct EmeaLiabilityCancellationInput {
    std::string cancellation_no{};
    std::string liability_ref{};
    bool lien_flag{};
    std::string broker_ref{};
    std::string port_of_loading{};
    int container_count{};
    bool approved_flag{};
    std::string country_code{};
    double reserve_amount{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string created_by{};
};

/// EmeaLiabilityCancellationRater archives emea liability cancellation for the quarter-end accrual.
class EmeaLiabilityCancellationRater {
public:
    explicit EmeaLiabilityCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityCancellationInput& in) const;
    double rateDiscountForTerm(const EmeaLiabilityCancellationInput& in) const;
    double rateCommissionByAge(const EmeaLiabilityCancellationInput& in) const;
    double rateLevyByAge(const EmeaLiabilityCancellationInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityCancellationInput& in) const;
    double rateReserve(const EmeaLiabilityCancellationInput& in) const;
    double rateLoadingForTerm(const EmeaLiabilityCancellationInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityCancellationInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityCancellationInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityCancellationInput& in) const;
    double rateLevyByRoute(const EmeaLiabilityCancellationInput& in) const;
    double rateReserveForTerm(const EmeaLiabilityCancellationInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
