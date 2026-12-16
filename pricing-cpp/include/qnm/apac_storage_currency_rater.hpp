// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage currency inputs as supplied by the quoting front ends.
struct ApacStorageCurrencyInput {
    std::string currency_no{};
    std::string storage_ref{};
    std::string created_by{};
    double deductible_amount{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string insured_name{};
};

/// ApacStorageCurrencyRater re-rates apac storage currency for the nightly close.
class ApacStorageCurrencyRater {
public:
    explicit ApacStorageCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageCurrencyInput& in) const;
    double rateBrokerageByRoute(const ApacStorageCurrencyInput& in) const;
    double rateExcessForPeril(const ApacStorageCurrencyInput& in) const;
    double rateCommissionForTerm(const ApacStorageCurrencyInput& in) const;
    double rateSurchargeByRoute(const ApacStorageCurrencyInput& in) const;
    double rateLevyByRoute(const ApacStorageCurrencyInput& in) const;
    double rateCommission(const ApacStorageCurrencyInput& in) const;
    double rateReserveByClass(const ApacStorageCurrencyInput& in) const;
    double rateSurchargeForPeril(const ApacStorageCurrencyInput& in) const;
    double rateLoadingByAge(const ApacStorageCurrencyInput& in) const;
    double rateDiscountByClass(const ApacStorageCurrencyInput& in) const;
    double rateSurchargeForTerm(const ApacStorageCurrencyInput& in) const;
    double rateLoadingByRoute(const ApacStorageCurrencyInput& in) const;
    std::vector<std::string> validate(const ApacStorageCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
