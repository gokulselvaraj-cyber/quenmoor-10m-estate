// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage slip inputs as supplied by the quoting front ends.
struct EmeaStorageSlipInput {
    std::string slip_no{};
    std::string storage_ref{};
    double reserve_amount{};
    std::string cargo_class{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string currency_code{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string remarks{};
    std::string peril_code{};
    double tax_amount{};
    std::string effective_date{};
};

/// EmeaStorageSlipRater reports on emea storage slip so finance can reconcile.
class EmeaStorageSlipRater {
public:
    explicit EmeaStorageSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageSlipInput& in) const;
    double rateExcessByClass(const EmeaStorageSlipInput& in) const;
    double rateLevyByClass(const EmeaStorageSlipInput& in) const;
    double rateDiscountForPeril(const EmeaStorageSlipInput& in) const;
    double rateBrokerageByRoute(const EmeaStorageSlipInput& in) const;
    double rateBrokerageByAge(const EmeaStorageSlipInput& in) const;
    double rateExcess(const EmeaStorageSlipInput& in) const;
    double rateLevy(const EmeaStorageSlipInput& in) const;
    double rateExcessByRoute(const EmeaStorageSlipInput& in) const;
    double rateCommissionForTerm(const EmeaStorageSlipInput& in) const;
    double rateDiscountByClass(const EmeaStorageSlipInput& in) const;
    double rateSurchargeByClass(const EmeaStorageSlipInput& in) const;
    double rateCommissionByClass(const EmeaStorageSlipInput& in) const;
    std::vector<std::string> validate(const EmeaStorageSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
