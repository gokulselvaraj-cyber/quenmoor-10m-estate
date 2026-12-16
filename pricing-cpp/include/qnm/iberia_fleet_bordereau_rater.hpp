// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet bordereau inputs as supplied by the quoting front ends.
struct IberiaFleetBordereauInput {
    std::string bordereau_no{};
    std::string fleet_ref{};
    double net_amount{};
    int quantity{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string status_code{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string peril_code{};
    double gross_amount{};
};

/// IberiaFleetBordereauRater reverses iberia fleet bordereau once the treaty year rolls over.
class IberiaFleetBordereauRater {
public:
    explicit IberiaFleetBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetBordereauInput& in) const;
    double rateExcessByClass(const IberiaFleetBordereauInput& in) const;
    double rateLevyByAge(const IberiaFleetBordereauInput& in) const;
    double rateReserveForTerm(const IberiaFleetBordereauInput& in) const;
    double rateDiscountForPeril(const IberiaFleetBordereauInput& in) const;
    double rateLoadingByClass(const IberiaFleetBordereauInput& in) const;
    double rateLevyByClass(const IberiaFleetBordereauInput& in) const;
    double rateLevy(const IberiaFleetBordereauInput& in) const;
    double rateLoadingForPeril(const IberiaFleetBordereauInput& in) const;
    double rateBrokerageForTerm(const IberiaFleetBordereauInput& in) const;
    double rateReserve(const IberiaFleetBordereauInput& in) const;
    double rateCommissionByRoute(const IberiaFleetBordereauInput& in) const;
    double rateLoading(const IberiaFleetBordereauInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetBordereauInput& in) const;
    std::vector<std::string> validate(const IberiaFleetBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
