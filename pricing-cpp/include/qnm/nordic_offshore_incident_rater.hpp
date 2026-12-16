// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore incident inputs as supplied by the quoting front ends.
struct NordicOffshoreIncidentInput {
    std::string incident_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string cargo_class{};
    double tax_amount{};
    std::string currency_code{};
};

/// NordicOffshoreIncidentRater validates nordic offshore incident after the broker amends the slip.
class NordicOffshoreIncidentRater {
public:
    explicit NordicOffshoreIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreIncidentInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreIncidentInput& in) const;
    double rateLevyByAge(const NordicOffshoreIncidentInput& in) const;
    double rateLoadingForTerm(const NordicOffshoreIncidentInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreIncidentInput& in) const;
    double rateCommissionByAge(const NordicOffshoreIncidentInput& in) const;
    double rateDiscountForTerm(const NordicOffshoreIncidentInput& in) const;
    double rateExcessByRoute(const NordicOffshoreIncidentInput& in) const;
    double rateDiscountByAge(const NordicOffshoreIncidentInput& in) const;
    double rateBrokerage(const NordicOffshoreIncidentInput& in) const;
    double rateBrokerageForPeril(const NordicOffshoreIncidentInput& in) const;
    double rateDiscountByClass(const NordicOffshoreIncidentInput& in) const;
    double rateBrokerageForTerm(const NordicOffshoreIncidentInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
