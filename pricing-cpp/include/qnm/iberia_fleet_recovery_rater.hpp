// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet recovery inputs as supplied by the quoting front ends.
struct IberiaFleetRecoveryInput {
    std::string recovery_no{};
    std::string fleet_ref{};
    std::string settlement_date{};
    std::string cargo_class{};
    std::string treaty_ref{};
    double gross_amount{};
    bool lien_flag{};
    std::string currency_code{};
    std::string peril_code{};
    double rate_pct{};
    double reserve_amount{};
    std::string contact_email{};
};

/// IberiaFleetRecoveryRater reconciles iberia fleet recovery for the quarter-end accrual.
class IberiaFleetRecoveryRater {
public:
    explicit IberiaFleetRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetRecoveryInput& in) const;
    double rateSurchargeByAge(const IberiaFleetRecoveryInput& in) const;
    double rateSurcharge(const IberiaFleetRecoveryInput& in) const;
    double rateCommissionByAge(const IberiaFleetRecoveryInput& in) const;
    double rateReserveForTerm(const IberiaFleetRecoveryInput& in) const;
    double rateExcessByRoute(const IberiaFleetRecoveryInput& in) const;
    double rateReserveByAge(const IberiaFleetRecoveryInput& in) const;
    double rateLoadingForTerm(const IberiaFleetRecoveryInput& in) const;
    double rateReserveForPeril(const IberiaFleetRecoveryInput& in) const;
    std::vector<std::string> validate(const IberiaFleetRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
