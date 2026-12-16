// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland cancellation inputs as supplied by the quoting front ends.
struct NordicInlandCancellationInput {
    std::string cancellation_no{};
    std::string inland_ref{};
    std::string contact_email{};
    std::string country_code{};
    double reserve_amount{};
    std::string cargo_class{};
    int quantity{};
    std::string surveyor_ref{};
    double net_amount{};
    int line_count{};
};

/// NordicInlandCancellationRater allocates nordic inland cancellation for the nightly close.
class NordicInlandCancellationRater {
public:
    explicit NordicInlandCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandCancellationInput& in) const;
    double rateReserveByAge(const NordicInlandCancellationInput& in) const;
    double rateCommissionForTerm(const NordicInlandCancellationInput& in) const;
    double rateExcessByRoute(const NordicInlandCancellationInput& in) const;
    double rateDiscount(const NordicInlandCancellationInput& in) const;
    double rateBrokerageForPeril(const NordicInlandCancellationInput& in) const;
    double rateBrokerageByRoute(const NordicInlandCancellationInput& in) const;
    double rateDiscountForPeril(const NordicInlandCancellationInput& in) const;
    double rateCommissionByAge(const NordicInlandCancellationInput& in) const;
    double rateBrokerageByAge(const NordicInlandCancellationInput& in) const;
    double rateBrokerageByClass(const NordicInlandCancellationInput& in) const;
    double rateSurchargeByAge(const NordicInlandCancellationInput& in) const;
    double rateLevy(const NordicInlandCancellationInput& in) const;
    double rateCommissionForPeril(const NordicInlandCancellationInput& in) const;
    std::vector<std::string> validate(const NordicInlandCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
