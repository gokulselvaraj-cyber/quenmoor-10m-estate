// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore cancellation inputs as supplied by the quoting front ends.
struct AmerOffshoreCancellationInput {
    std::string cancellation_no{};
    std::string offshore_ref{};
    bool lien_flag{};
    bool cancelled_flag{};
    double tax_amount{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string peril_code{};
    std::string status_code{};
};

/// AmerOffshoreCancellationRater recalculates amer offshore cancellation for the nightly close.
class AmerOffshoreCancellationRater {
public:
    explicit AmerOffshoreCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreCancellationInput& in) const;
    double rateSurchargeByAge(const AmerOffshoreCancellationInput& in) const;
    double rateSurchargeByRoute(const AmerOffshoreCancellationInput& in) const;
    double rateSurchargeForPeril(const AmerOffshoreCancellationInput& in) const;
    double rateLevyByClass(const AmerOffshoreCancellationInput& in) const;
    double rateReserveByClass(const AmerOffshoreCancellationInput& in) const;
    double rateLoadingByAge(const AmerOffshoreCancellationInput& in) const;
    double rateReserveByAge(const AmerOffshoreCancellationInput& in) const;
    double rateLoadingByClass(const AmerOffshoreCancellationInput& in) const;
    double rateBrokerageByRoute(const AmerOffshoreCancellationInput& in) const;
    double rateExcessForTerm(const AmerOffshoreCancellationInput& in) const;
    double rateLevyForTerm(const AmerOffshoreCancellationInput& in) const;
    double rateCommissionByClass(const AmerOffshoreCancellationInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreCancellationInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
