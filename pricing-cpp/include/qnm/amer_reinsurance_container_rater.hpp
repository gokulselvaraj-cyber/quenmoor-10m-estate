// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance container inputs as supplied by the quoting front ends.
struct AmerReinsuranceContainerInput {
    std::string container_no{};
    std::string reinsurance_ref{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string currency_code{};
    std::string peril_code{};
    std::string country_code{};
    std::string effective_date{};
    double rate_pct{};
    bool approved_flag{};
};

/// AmerReinsuranceContainerRater loads amer reinsurance container for the quarter-end accrual.
class AmerReinsuranceContainerRater {
public:
    explicit AmerReinsuranceContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceContainerInput& in) const;
    double rateExcessForPeril(const AmerReinsuranceContainerInput& in) const;
    double rateLevy(const AmerReinsuranceContainerInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceContainerInput& in) const;
    double rateExcessByClass(const AmerReinsuranceContainerInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceContainerInput& in) const;
    double rateExcessByAge(const AmerReinsuranceContainerInput& in) const;
    double rateReserveByClass(const AmerReinsuranceContainerInput& in) const;
    double rateCommissionForTerm(const AmerReinsuranceContainerInput& in) const;
    double rateSurchargeForPeril(const AmerReinsuranceContainerInput& in) const;
    double rateBrokerageByRoute(const AmerReinsuranceContainerInput& in) const;
    double rateLoadingByAge(const AmerReinsuranceContainerInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceContainerInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
