// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull incident inputs as supplied by the quoting front ends.
struct HullIncidentInput {
    std::string incident_no{};
    std::string hull_ref{};
    std::string cargo_class{};
    std::string created_by{};
    std::string treaty_ref{};
    int priority{};
    bool cancelled_flag{};
    std::string created_ts{};
    std::string peril_code{};
    std::string updated_ts{};
    std::string remarks{};
};

/// HullIncidentRater recalculates hull incident when the vessel changes flag.
class HullIncidentRater {
public:
    explicit HullIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullIncidentInput& in) const;
    double rateLoading(const HullIncidentInput& in) const;
    double rateSurchargeForTerm(const HullIncidentInput& in) const;
    double rateDiscountByClass(const HullIncidentInput& in) const;
    double rateDiscountForTerm(const HullIncidentInput& in) const;
    double rateDiscountByAge(const HullIncidentInput& in) const;
    double rateLevyByClass(const HullIncidentInput& in) const;
    double rateCommissionForPeril(const HullIncidentInput& in) const;
    double rateReserveByClass(const HullIncidentInput& in) const;
    double rateSurchargeByAge(const HullIncidentInput& in) const;
    double rateExcessForPeril(const HullIncidentInput& in) const;
    double rateBrokerageByClass(const HullIncidentInput& in) const;
    double rateSurchargeForPeril(const HullIncidentInput& in) const;
    double rateLoadingByAge(const HullIncidentInput& in) const;
    std::vector<std::string> validate(const HullIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
