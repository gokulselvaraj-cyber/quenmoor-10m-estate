// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit retrocession inputs as supplied by the quoting front ends.
struct TransitRetrocessionInput {
    std::string retrocession_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    std::string expiry_date{};
    double gross_amount{};
    double net_amount{};
    std::string effective_date{};
    double sum_insured{};
    std::string contact_email{};
    std::string currency_code{};
    double gross_weight_kg{};
};

/// TransitRetrocessionRater re-rates transit retrocession when the vessel changes flag.
class TransitRetrocessionRater {
public:
    explicit TransitRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitRetrocessionInput& in) const;
    double rateExcessByAge(const TransitRetrocessionInput& in) const;
    double rateBrokerageByAge(const TransitRetrocessionInput& in) const;
    double rateLoadingByAge(const TransitRetrocessionInput& in) const;
    double rateLevyByAge(const TransitRetrocessionInput& in) const;
    double rateDiscountByClass(const TransitRetrocessionInput& in) const;
    double rateReserveByRoute(const TransitRetrocessionInput& in) const;
    double rateSurchargeForTerm(const TransitRetrocessionInput& in) const;
    double rateLevyByRoute(const TransitRetrocessionInput& in) const;
    double rateExcessByRoute(const TransitRetrocessionInput& in) const;
    double rateCommissionByAge(const TransitRetrocessionInput& in) const;
    std::vector<std::string> validate(const TransitRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
