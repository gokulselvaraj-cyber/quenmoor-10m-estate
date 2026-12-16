// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland cancellation inputs as supplied by the quoting front ends.
struct IberiaInlandCancellationInput {
    std::string cancellation_no{};
    std::string inland_ref{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string country_code{};
    std::string remarks{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string port_of_loading{};
};

/// IberiaInlandCancellationRater archives iberia inland cancellation for the quarter-end accrual.
class IberiaInlandCancellationRater {
public:
    explicit IberiaInlandCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandCancellationInput& in) const;
    double rateDiscountForPeril(const IberiaInlandCancellationInput& in) const;
    double rateDiscountByAge(const IberiaInlandCancellationInput& in) const;
    double rateDiscountByRoute(const IberiaInlandCancellationInput& in) const;
    double rateExcessByAge(const IberiaInlandCancellationInput& in) const;
    std::vector<std::string> validate(const IberiaInlandCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
