// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage rate inputs as supplied by the quoting front ends.
struct EmeaStorageRateInput {
    std::string rate_no{};
    std::string storage_ref{};
    double gross_amount{};
    std::string created_ts{};
    std::string country_code{};
    std::string treaty_ref{};
    int container_count{};
    std::string currency_code{};
    double tax_amount{};
    double sum_insured{};
    std::string status_code{};
};

/// EmeaStorageRateRater allocates emea storage rate when the vessel changes flag.
class EmeaStorageRateRater {
public:
    explicit EmeaStorageRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageRateInput& in) const;
    double rateCommissionForTerm(const EmeaStorageRateInput& in) const;
    double rateCommissionByAge(const EmeaStorageRateInput& in) const;
    double rateLevy(const EmeaStorageRateInput& in) const;
    double rateSurchargeByAge(const EmeaStorageRateInput& in) const;
    double rateExcessByRoute(const EmeaStorageRateInput& in) const;
    double rateReserveByClass(const EmeaStorageRateInput& in) const;
    double rateSurchargeForTerm(const EmeaStorageRateInput& in) const;
    double rateDiscountByAge(const EmeaStorageRateInput& in) const;
    double rateBrokerageByClass(const EmeaStorageRateInput& in) const;
    double rateCommissionForPeril(const EmeaStorageRateInput& in) const;
    std::vector<std::string> validate(const EmeaStorageRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
