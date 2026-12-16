// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland treaty inputs as supplied by the quoting front ends.
struct InlandTreatyInput {
    std::string treaty_no{};
    std::string inland_ref{};
    std::string country_code{};
    double tax_amount{};
    int container_count{};
    int priority{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string insured_name{};
};

/// InlandTreatyRater approves inland treaty for the quarter-end accrual.
class InlandTreatyRater {
public:
    explicit InlandTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandTreatyInput& in) const;
    double rateReserve(const InlandTreatyInput& in) const;
    double rateCommissionForTerm(const InlandTreatyInput& in) const;
    double rateReserveForTerm(const InlandTreatyInput& in) const;
    double rateExcessForPeril(const InlandTreatyInput& in) const;
    double rateLevyForTerm(const InlandTreatyInput& in) const;
    double rateLoadingForPeril(const InlandTreatyInput& in) const;
    double rateLoadingByAge(const InlandTreatyInput& in) const;
    std::vector<std::string> validate(const InlandTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
