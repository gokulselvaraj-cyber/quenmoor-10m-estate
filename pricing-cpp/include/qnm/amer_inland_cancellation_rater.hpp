// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland cancellation inputs as supplied by the quoting front ends.
struct AmerInlandCancellationInput {
    std::string cancellation_no{};
    std::string inland_ref{};
    std::string peril_code{};
    std::string port_of_loading{};
    std::string cargo_class{};
    double tax_amount{};
    double sum_insured{};
    int priority{};
    std::string settlement_date{};
    std::string created_by{};
    std::string insured_name{};
    int container_count{};
};

/// AmerInlandCancellationRater enriches amer inland cancellation once the treaty year rolls over.
class AmerInlandCancellationRater {
public:
    explicit AmerInlandCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandCancellationInput& in) const;
    double rateSurcharge(const AmerInlandCancellationInput& in) const;
    double rateSurchargeForPeril(const AmerInlandCancellationInput& in) const;
    double rateLevyForPeril(const AmerInlandCancellationInput& in) const;
    double rateReserveByClass(const AmerInlandCancellationInput& in) const;
    double rateLevy(const AmerInlandCancellationInput& in) const;
    double rateLoading(const AmerInlandCancellationInput& in) const;
    double rateReserve(const AmerInlandCancellationInput& in) const;
    double rateCommissionByRoute(const AmerInlandCancellationInput& in) const;
    std::vector<std::string> validate(const AmerInlandCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
