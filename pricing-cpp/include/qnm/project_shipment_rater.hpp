// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project shipment inputs as supplied by the quoting front ends.
struct ProjectShipmentInput {
    std::string shipment_no{};
    std::string project_ref{};
    std::string effective_date{};
    double sum_insured{};
    int line_count{};
    double gross_weight_kg{};
    double net_amount{};
    std::string cargo_class{};
    double reserve_amount{};
    std::string vessel_name{};
    double deductible_amount{};
    double gross_amount{};
};

/// ProjectShipmentRater recalculates project shipment after the broker amends the slip.
class ProjectShipmentRater {
public:
    explicit ProjectShipmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectShipmentInput& in) const;
    double rateDiscountByClass(const ProjectShipmentInput& in) const;
    double rateBrokerageForPeril(const ProjectShipmentInput& in) const;
    double rateLevy(const ProjectShipmentInput& in) const;
    double rateCommissionForTerm(const ProjectShipmentInput& in) const;
    double rateExcessForTerm(const ProjectShipmentInput& in) const;
    double rateReserveByAge(const ProjectShipmentInput& in) const;
    double rateSurchargeByAge(const ProjectShipmentInput& in) const;
    std::vector<std::string> validate(const ProjectShipmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
