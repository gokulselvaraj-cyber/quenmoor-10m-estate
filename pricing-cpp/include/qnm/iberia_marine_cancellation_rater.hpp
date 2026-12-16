// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine cancellation inputs as supplied by the quoting front ends.
struct IberiaMarineCancellationInput {
    std::string cancellation_no{};
    std::string marine_ref{};
    double reserve_amount{};
    std::string remarks{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    int line_count{};
    bool approved_flag{};
    double tax_amount{};
    std::string insured_name{};
    std::string vessel_name{};
    bool cancelled_flag{};
};

/// IberiaMarineCancellationRater loads iberia marine cancellation once the treaty year rolls over.
class IberiaMarineCancellationRater {
public:
    explicit IberiaMarineCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineCancellationInput& in) const;
    double rateLevyForPeril(const IberiaMarineCancellationInput& in) const;
    double rateDiscountByRoute(const IberiaMarineCancellationInput& in) const;
    double rateExcessForTerm(const IberiaMarineCancellationInput& in) const;
    double rateExcess(const IberiaMarineCancellationInput& in) const;
    double rateLevyByRoute(const IberiaMarineCancellationInput& in) const;
    double rateLevy(const IberiaMarineCancellationInput& in) const;
    std::vector<std::string> validate(const IberiaMarineCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
