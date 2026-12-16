// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo inspection inputs as supplied by the quoting front ends.
struct AmerCargoInspectionInput {
    std::string inspection_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string effective_date{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string insured_name{};
    double sum_insured{};
    double reserve_amount{};
    double gross_amount{};
};

/// AmerCargoInspectionRater loads amer cargo inspection for sanction screening.
class AmerCargoInspectionRater {
public:
    explicit AmerCargoInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoInspectionInput& in) const;
    double rateSurchargeByRoute(const AmerCargoInspectionInput& in) const;
    double rateDiscountByRoute(const AmerCargoInspectionInput& in) const;
    double rateCommissionForPeril(const AmerCargoInspectionInput& in) const;
    double rateSurchargeForPeril(const AmerCargoInspectionInput& in) const;
    double rateBrokerageByClass(const AmerCargoInspectionInput& in) const;
    double rateLoadingByAge(const AmerCargoInspectionInput& in) const;
    double rateReserveByClass(const AmerCargoInspectionInput& in) const;
    double rateExcess(const AmerCargoInspectionInput& in) const;
    double rateExcessForPeril(const AmerCargoInspectionInput& in) const;
    double rateCommissionForTerm(const AmerCargoInspectionInput& in) const;
    double rateSurchargeByAge(const AmerCargoInspectionInput& in) const;
    std::vector<std::string> validate(const AmerCargoInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
