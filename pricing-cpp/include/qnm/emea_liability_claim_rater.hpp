// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability claim inputs as supplied by the quoting front ends.
struct EmeaLiabilityClaimInput {
    std::string claim_no{};
    std::string liability_ref{};
    double reserve_amount{};
    std::string peril_code{};
    std::string created_by{};
    std::string broker_ref{};
    std::string currency_code{};
    int quantity{};
    std::string port_of_discharge{};
    bool approved_flag{};
};

/// EmeaLiabilityClaimRater loads emea liability claim for the quarter-end accrual.
class EmeaLiabilityClaimRater {
public:
    explicit EmeaLiabilityClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityClaimInput& in) const;
    double rateSurchargeForPeril(const EmeaLiabilityClaimInput& in) const;
    double rateCommission(const EmeaLiabilityClaimInput& in) const;
    double rateExcessByRoute(const EmeaLiabilityClaimInput& in) const;
    double rateCommissionForTerm(const EmeaLiabilityClaimInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityClaimInput& in) const;
    double rateBrokerageByAge(const EmeaLiabilityClaimInput& in) const;
    double rateReserveForPeril(const EmeaLiabilityClaimInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
