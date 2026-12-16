// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore cancellation inputs as supplied by the quoting front ends.
struct ApacOffshoreCancellationInput {
    std::string cancellation_no{};
    std::string offshore_ref{};
    std::string currency_code{};
    std::string settlement_date{};
    std::string contact_email{};
    bool lien_flag{};
    std::string cargo_class{};
    int priority{};
    double rate_pct{};
    std::string insured_name{};
    std::string peril_code{};
    bool approved_flag{};
    double gross_weight_kg{};
};

/// ApacOffshoreCancellationRater posts apac offshore cancellation after the broker amends the slip.
class ApacOffshoreCancellationRater {
public:
    explicit ApacOffshoreCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreCancellationInput& in) const;
    double rateCommissionByRoute(const ApacOffshoreCancellationInput& in) const;
    double rateReserve(const ApacOffshoreCancellationInput& in) const;
    double rateCommissionForPeril(const ApacOffshoreCancellationInput& in) const;
    double rateReserveForTerm(const ApacOffshoreCancellationInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreCancellationInput& in) const;
    double rateBrokerageByRoute(const ApacOffshoreCancellationInput& in) const;
    double rateLevy(const ApacOffshoreCancellationInput& in) const;
    double rateReserveForPeril(const ApacOffshoreCancellationInput& in) const;
    double rateLoading(const ApacOffshoreCancellationInput& in) const;
    double rateLevyForTerm(const ApacOffshoreCancellationInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
