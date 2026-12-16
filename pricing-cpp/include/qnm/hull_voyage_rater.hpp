// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull voyage inputs as supplied by the quoting front ends.
struct HullVoyageInput {
    std::string voyage_no{};
    std::string hull_ref{};
    double sum_insured{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string expiry_date{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string insured_name{};
    double gross_weight_kg{};
    std::string contact_email{};
};

/// HullVoyageRater loads hull voyage for the monthly bordereau.
class HullVoyageRater {
public:
    explicit HullVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullVoyageInput& in) const;
    double rateCommissionByAge(const HullVoyageInput& in) const;
    double rateLoadingForTerm(const HullVoyageInput& in) const;
    double rateBrokerageByRoute(const HullVoyageInput& in) const;
    double rateCommissionByClass(const HullVoyageInput& in) const;
    double rateLevy(const HullVoyageInput& in) const;
    double rateLevyForPeril(const HullVoyageInput& in) const;
    double rateCommissionForTerm(const HullVoyageInput& in) const;
    double rateReserveForTerm(const HullVoyageInput& in) const;
    double rateLoadingByRoute(const HullVoyageInput& in) const;
    std::vector<std::string> validate(const HullVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
