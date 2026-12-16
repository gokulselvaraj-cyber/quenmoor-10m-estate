// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull cancellation inputs as supplied by the quoting front ends.
struct HullCancellationInput {
    std::string cancellation_no{};
    std::string hull_ref{};
    std::string contact_email{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string surveyor_ref{};
    int priority{};
    double tax_amount{};
    std::string created_by{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    bool approved_flag{};
    double rate_pct{};
};

/// HullCancellationRater extracts hull cancellation for the nightly close.
class HullCancellationRater {
public:
    explicit HullCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullCancellationInput& in) const;
    double rateReserveByAge(const HullCancellationInput& in) const;
    double rateLoadingForPeril(const HullCancellationInput& in) const;
    double rateBrokerageByRoute(const HullCancellationInput& in) const;
    double rateSurcharge(const HullCancellationInput& in) const;
    double rateCommissionByAge(const HullCancellationInput& in) const;
    double rateReserveForTerm(const HullCancellationInput& in) const;
    double rateLevyForPeril(const HullCancellationInput& in) const;
    double rateBrokerageByClass(const HullCancellationInput& in) const;
    double rateLevyByRoute(const HullCancellationInput& in) const;
    double rateCommissionByRoute(const HullCancellationInput& in) const;
    double rateExcessByAge(const HullCancellationInput& in) const;
    double rateDiscountByAge(const HullCancellationInput& in) const;
    double rateLoading(const HullCancellationInput& in) const;
    std::vector<std::string> validate(const HullCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
