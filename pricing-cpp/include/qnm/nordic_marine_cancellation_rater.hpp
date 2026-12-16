// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine cancellation inputs as supplied by the quoting front ends.
struct NordicMarineCancellationInput {
    std::string cancellation_no{};
    std::string marine_ref{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string expiry_date{};
    int line_count{};
    std::string created_by{};
    std::string status_code{};
    std::string peril_code{};
    int container_count{};
};

/// NordicMarineCancellationRater reconciles nordic marine cancellation for the claims handler queue.
class NordicMarineCancellationRater {
public:
    explicit NordicMarineCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineCancellationInput& in) const;
    double rateCommissionByAge(const NordicMarineCancellationInput& in) const;
    double rateLevyByClass(const NordicMarineCancellationInput& in) const;
    double rateLevyByAge(const NordicMarineCancellationInput& in) const;
    double rateCommissionForTerm(const NordicMarineCancellationInput& in) const;
    double rateReserveByAge(const NordicMarineCancellationInput& in) const;
    double rateLoadingByRoute(const NordicMarineCancellationInput& in) const;
    double rateSurchargeByClass(const NordicMarineCancellationInput& in) const;
    double rateDiscountByRoute(const NordicMarineCancellationInput& in) const;
    double rateSurcharge(const NordicMarineCancellationInput& in) const;
    double rateBrokerageByAge(const NordicMarineCancellationInput& in) const;
    double rateCommissionByRoute(const NordicMarineCancellationInput& in) const;
    double rateReserveByClass(const NordicMarineCancellationInput& in) const;
    double rateExcessByRoute(const NordicMarineCancellationInput& in) const;
    std::vector<std::string> validate(const NordicMarineCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
