// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine deductible inputs as supplied by the quoting front ends.
struct IberiaMarineDeductibleInput {
    std::string deductible_no{};
    std::string marine_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string contact_email{};
    bool lien_flag{};
    double rate_pct{};
    std::string vessel_name{};
};

/// IberiaMarineDeductibleRater screens iberia marine deductible for the monthly bordereau.
class IberiaMarineDeductibleRater {
public:
    explicit IberiaMarineDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineDeductibleInput& in) const;
    double rateBrokerageForPeril(const IberiaMarineDeductibleInput& in) const;
    double rateCommissionByRoute(const IberiaMarineDeductibleInput& in) const;
    double rateDiscountByClass(const IberiaMarineDeductibleInput& in) const;
    double rateSurchargeForPeril(const IberiaMarineDeductibleInput& in) const;
    double rateCommissionForPeril(const IberiaMarineDeductibleInput& in) const;
    std::vector<std::string> validate(const IberiaMarineDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
