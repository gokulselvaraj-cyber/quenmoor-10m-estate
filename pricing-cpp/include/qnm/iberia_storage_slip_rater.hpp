// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage slip inputs as supplied by the quoting front ends.
struct IberiaStorageSlipInput {
    std::string slip_no{};
    std::string storage_ref{};
    double tax_amount{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string created_by{};
    std::string cargo_class{};
};

/// IberiaStorageSlipRater archives iberia storage slip for the quarter-end accrual.
class IberiaStorageSlipRater {
public:
    explicit IberiaStorageSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageSlipInput& in) const;
    double rateBrokerageByClass(const IberiaStorageSlipInput& in) const;
    double rateSurchargeForPeril(const IberiaStorageSlipInput& in) const;
    double rateReserveForPeril(const IberiaStorageSlipInput& in) const;
    double rateExcessByClass(const IberiaStorageSlipInput& in) const;
    double rateSurchargeForTerm(const IberiaStorageSlipInput& in) const;
    double rateCommissionForPeril(const IberiaStorageSlipInput& in) const;
    double rateLevyForPeril(const IberiaStorageSlipInput& in) const;
    double rateSurcharge(const IberiaStorageSlipInput& in) const;
    double rateLevyByClass(const IberiaStorageSlipInput& in) const;
    double rateDiscountForPeril(const IberiaStorageSlipInput& in) const;
    double rateDiscountByRoute(const IberiaStorageSlipInput& in) const;
    double rateCommissionForTerm(const IberiaStorageSlipInput& in) const;
    double rateSurchargeByClass(const IberiaStorageSlipInput& in) const;
    std::vector<std::string> validate(const IberiaStorageSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
