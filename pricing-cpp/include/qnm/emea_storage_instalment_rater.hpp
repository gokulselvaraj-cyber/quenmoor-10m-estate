// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage instalment inputs as supplied by the quoting front ends.
struct EmeaStorageInstalmentInput {
    std::string instalment_no{};
    std::string storage_ref{};
    bool cancelled_flag{};
    double sum_insured{};
    int priority{};
    std::string vessel_name{};
    std::string created_by{};
    int quantity{};
    std::string country_code{};
    std::string updated_ts{};
    double gross_amount{};
    std::string effective_date{};
};

/// EmeaStorageInstalmentRater reconciles emea storage instalment for the quarter-end accrual.
class EmeaStorageInstalmentRater {
public:
    explicit EmeaStorageInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageInstalmentInput& in) const;
    double rateDiscountByRoute(const EmeaStorageInstalmentInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageInstalmentInput& in) const;
    double rateReserveByClass(const EmeaStorageInstalmentInput& in) const;
    double rateLoadingForPeril(const EmeaStorageInstalmentInput& in) const;
    double rateCommissionForPeril(const EmeaStorageInstalmentInput& in) const;
    double rateCommissionByAge(const EmeaStorageInstalmentInput& in) const;
    double rateExcessForPeril(const EmeaStorageInstalmentInput& in) const;
    double rateReserveForPeril(const EmeaStorageInstalmentInput& in) const;
    double rateDiscountForPeril(const EmeaStorageInstalmentInput& in) const;
    double rateBrokerageForPeril(const EmeaStorageInstalmentInput& in) const;
    double rateSurchargeByRoute(const EmeaStorageInstalmentInput& in) const;
    double rateLoading(const EmeaStorageInstalmentInput& in) const;
    double rateReserveByAge(const EmeaStorageInstalmentInput& in) const;
    std::vector<std::string> validate(const EmeaStorageInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
