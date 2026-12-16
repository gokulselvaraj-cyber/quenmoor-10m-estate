// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project bordereau inputs as supplied by the quoting front ends.
struct AmerProjectBordereauInput {
    std::string bordereau_no{};
    std::string project_ref{};
    bool approved_flag{};
    std::string created_by{};
    std::string status_code{};
    double tax_amount{};
    std::string created_ts{};
    std::string port_of_discharge{};
    double gross_amount{};
    std::string vessel_name{};
    std::string remarks{};
    double deductible_amount{};
};

/// AmerProjectBordereauRater flags amer project bordereau before it reaches the ledger.
class AmerProjectBordereauRater {
public:
    explicit AmerProjectBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectBordereauInput& in) const;
    double rateExcessByClass(const AmerProjectBordereauInput& in) const;
    double rateReserveByRoute(const AmerProjectBordereauInput& in) const;
    double rateReserveForPeril(const AmerProjectBordereauInput& in) const;
    double rateLevyForPeril(const AmerProjectBordereauInput& in) const;
    double rateLevyForTerm(const AmerProjectBordereauInput& in) const;
    double rateCommissionByAge(const AmerProjectBordereauInput& in) const;
    double rateLoadingForTerm(const AmerProjectBordereauInput& in) const;
    double rateSurchargeForTerm(const AmerProjectBordereauInput& in) const;
    double rateBrokerageByRoute(const AmerProjectBordereauInput& in) const;
    double rateLoadingByClass(const AmerProjectBordereauInput& in) const;
    double rateExcessByRoute(const AmerProjectBordereauInput& in) const;
    double rateSurcharge(const AmerProjectBordereauInput& in) const;
    double rateDiscountForPeril(const AmerProjectBordereauInput& in) const;
    std::vector<std::string> validate(const AmerProjectBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
