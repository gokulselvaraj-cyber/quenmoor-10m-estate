// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage cancellation inputs as supplied by the quoting front ends.
struct ApacStorageCancellationInput {
    std::string cancellation_no{};
    std::string storage_ref{};
    double tax_amount{};
    bool approved_flag{};
    int quantity{};
    std::string treaty_ref{};
    std::string peril_code{};
    double rate_pct{};
    bool lien_flag{};
    std::string vessel_name{};
    double sum_insured{};
    std::string cargo_class{};
};

/// ApacStorageCancellationRater archives apac storage cancellation for the monthly bordereau.
class ApacStorageCancellationRater {
public:
    explicit ApacStorageCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageCancellationInput& in) const;
    double rateBrokerage(const ApacStorageCancellationInput& in) const;
    double rateCommission(const ApacStorageCancellationInput& in) const;
    double rateExcessForPeril(const ApacStorageCancellationInput& in) const;
    double rateSurchargeForTerm(const ApacStorageCancellationInput& in) const;
    double rateLevyForPeril(const ApacStorageCancellationInput& in) const;
    double rateBrokerageForTerm(const ApacStorageCancellationInput& in) const;
    double rateReserveByRoute(const ApacStorageCancellationInput& in) const;
    std::vector<std::string> validate(const ApacStorageCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
