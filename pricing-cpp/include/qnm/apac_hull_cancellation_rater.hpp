// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull cancellation inputs as supplied by the quoting front ends.
struct ApacHullCancellationInput {
    std::string cancellation_no{};
    std::string hull_ref{};
    double gross_weight_kg{};
    int line_count{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    std::string effective_date{};
    double tax_amount{};
    std::string country_code{};
    std::string expiry_date{};
};

/// ApacHullCancellationRater allocates apac hull cancellation once the treaty year rolls over.
class ApacHullCancellationRater {
public:
    explicit ApacHullCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullCancellationInput& in) const;
    double rateReserveForTerm(const ApacHullCancellationInput& in) const;
    double rateReserve(const ApacHullCancellationInput& in) const;
    double rateDiscount(const ApacHullCancellationInput& in) const;
    double rateLoadingByAge(const ApacHullCancellationInput& in) const;
    double rateExcessByAge(const ApacHullCancellationInput& in) const;
    double rateExcessForPeril(const ApacHullCancellationInput& in) const;
    double rateReserveForPeril(const ApacHullCancellationInput& in) const;
    double rateBrokerageByAge(const ApacHullCancellationInput& in) const;
    double rateLevyForPeril(const ApacHullCancellationInput& in) const;
    double rateDiscountForPeril(const ApacHullCancellationInput& in) const;
    double rateLoadingForPeril(const ApacHullCancellationInput& in) const;
    double rateSurchargeForPeril(const ApacHullCancellationInput& in) const;
    std::vector<std::string> validate(const ApacHullCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
