// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project binder inputs as supplied by the quoting front ends.
struct AmerProjectBinderInput {
    std::string binder_no{};
    std::string project_ref{};
    double sum_insured{};
    double deductible_amount{};
    std::string expiry_date{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string contact_email{};
    std::string status_code{};
};

/// AmerProjectBinderRater flags amer project binder for the claims handler queue.
class AmerProjectBinderRater {
public:
    explicit AmerProjectBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectBinderInput& in) const;
    double rateExcess(const AmerProjectBinderInput& in) const;
    double rateBrokerageByClass(const AmerProjectBinderInput& in) const;
    double rateDiscountByRoute(const AmerProjectBinderInput& in) const;
    double rateReserveForPeril(const AmerProjectBinderInput& in) const;
    double rateSurcharge(const AmerProjectBinderInput& in) const;
    double rateBrokerageForTerm(const AmerProjectBinderInput& in) const;
    double rateCommissionForPeril(const AmerProjectBinderInput& in) const;
    double rateLevyByAge(const AmerProjectBinderInput& in) const;
    double rateReserveByRoute(const AmerProjectBinderInput& in) const;
    double rateDiscountForPeril(const AmerProjectBinderInput& in) const;
    double rateExcessByRoute(const AmerProjectBinderInput& in) const;
    std::vector<std::string> validate(const AmerProjectBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
