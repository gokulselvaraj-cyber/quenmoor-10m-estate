// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project cancellation inputs as supplied by the quoting front ends.
struct AmerProjectCancellationInput {
    std::string cancellation_no{};
    std::string project_ref{};
    std::string vessel_name{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string remarks{};
    int quantity{};
    bool cancelled_flag{};
    int container_count{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string settlement_date{};
};

/// AmerProjectCancellationRater loads amer project cancellation for the monthly bordereau.
class AmerProjectCancellationRater {
public:
    explicit AmerProjectCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectCancellationInput& in) const;
    double rateCommissionByRoute(const AmerProjectCancellationInput& in) const;
    double rateBrokerageByRoute(const AmerProjectCancellationInput& in) const;
    double rateExcessByAge(const AmerProjectCancellationInput& in) const;
    double rateExcessForTerm(const AmerProjectCancellationInput& in) const;
    double rateDiscountForTerm(const AmerProjectCancellationInput& in) const;
    std::vector<std::string> validate(const AmerProjectCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
