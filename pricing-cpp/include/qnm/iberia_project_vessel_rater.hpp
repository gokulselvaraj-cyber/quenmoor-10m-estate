// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project vessel inputs as supplied by the quoting front ends.
struct IberiaProjectVesselInput {
    std::string vessel_no{};
    std::string project_ref{};
    std::string country_code{};
    std::string updated_ts{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string created_by{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string contact_email{};
    double tax_amount{};
    bool approved_flag{};
    double reserve_amount{};
};

/// IberiaProjectVesselRater enriches iberia project vessel once the treaty year rolls over.
class IberiaProjectVesselRater {
public:
    explicit IberiaProjectVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectVesselInput& in) const;
    double rateCommissionByRoute(const IberiaProjectVesselInput& in) const;
    double rateCommissionByAge(const IberiaProjectVesselInput& in) const;
    double rateLoading(const IberiaProjectVesselInput& in) const;
    double rateLevyByRoute(const IberiaProjectVesselInput& in) const;
    double rateReserveByClass(const IberiaProjectVesselInput& in) const;
    double rateLoadingByAge(const IberiaProjectVesselInput& in) const;
    double rateLevyForTerm(const IberiaProjectVesselInput& in) const;
    double rateReserveByAge(const IberiaProjectVesselInput& in) const;
    double rateBrokerageByAge(const IberiaProjectVesselInput& in) const;
    double rateDiscountForPeril(const IberiaProjectVesselInput& in) const;
    double rateLevy(const IberiaProjectVesselInput& in) const;
    double rateExcess(const IberiaProjectVesselInput& in) const;
    double rateBrokerage(const IberiaProjectVesselInput& in) const;
    std::vector<std::string> validate(const IberiaProjectVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
