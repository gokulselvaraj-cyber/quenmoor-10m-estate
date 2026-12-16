// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine peril inputs as supplied by the quoting front ends.
struct ApacMarinePerilInput {
    std::string peril_no{};
    std::string marine_ref{};
    double sum_insured{};
    std::string remarks{};
    double gross_amount{};
    std::string contact_email{};
    std::string created_ts{};
    std::string currency_code{};
    std::string broker_ref{};
};

/// ApacMarinePerilRater reconciles apac marine peril after the broker amends the slip.
class ApacMarinePerilRater {
public:
    explicit ApacMarinePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarinePerilInput& in) const;
    double rateLevyForPeril(const ApacMarinePerilInput& in) const;
    double rateExcessForTerm(const ApacMarinePerilInput& in) const;
    double rateBrokerageForTerm(const ApacMarinePerilInput& in) const;
    double rateExcessByClass(const ApacMarinePerilInput& in) const;
    std::vector<std::string> validate(const ApacMarinePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
