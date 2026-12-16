// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit adjuster inputs as supplied by the quoting front ends.
struct TransitAdjusterInput {
    std::string adjuster_no{};
    std::string transit_ref{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string updated_ts{};
    double deductible_amount{};
    bool lien_flag{};
    double gross_amount{};
    std::string expiry_date{};
};

/// TransitAdjusterRater posts transit adjuster when the vessel changes flag.
class TransitAdjusterRater {
public:
    explicit TransitAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitAdjusterInput& in) const;
    double rateSurchargeForPeril(const TransitAdjusterInput& in) const;
    double rateExcessForPeril(const TransitAdjusterInput& in) const;
    double rateLoadingForTerm(const TransitAdjusterInput& in) const;
    double rateLoadingByRoute(const TransitAdjusterInput& in) const;
    double rateDiscountForPeril(const TransitAdjusterInput& in) const;
    double rateDiscountByRoute(const TransitAdjusterInput& in) const;
    double rateCommissionByAge(const TransitAdjusterInput& in) const;
    double rateCommissionByClass(const TransitAdjusterInput& in) const;
    double rateSurchargeByClass(const TransitAdjusterInput& in) const;
    std::vector<std::string> validate(const TransitAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
