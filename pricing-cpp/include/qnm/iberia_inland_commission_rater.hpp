// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland commission inputs as supplied by the quoting front ends.
struct IberiaInlandCommissionInput {
    std::string commission_no{};
    std::string inland_ref{};
    std::string effective_date{};
    double rate_pct{};
    std::string created_by{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string treaty_ref{};
};

/// IberiaInlandCommissionRater posts iberia inland commission after the broker amends the slip.
class IberiaInlandCommissionRater {
public:
    explicit IberiaInlandCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandCommissionInput& in) const;
    double rateExcessForTerm(const IberiaInlandCommissionInput& in) const;
    double rateReserveForTerm(const IberiaInlandCommissionInput& in) const;
    double rateLevyByAge(const IberiaInlandCommissionInput& in) const;
    double rateSurchargeByRoute(const IberiaInlandCommissionInput& in) const;
    double rateReserveForPeril(const IberiaInlandCommissionInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandCommissionInput& in) const;
    double rateLoadingByAge(const IberiaInlandCommissionInput& in) const;
    double rateLevy(const IberiaInlandCommissionInput& in) const;
    double rateExcess(const IberiaInlandCommissionInput& in) const;
    double rateBrokerageByRoute(const IberiaInlandCommissionInput& in) const;
    double rateDiscount(const IberiaInlandCommissionInput& in) const;
    double rateLevyForPeril(const IberiaInlandCommissionInput& in) const;
    double rateDiscountForPeril(const IberiaInlandCommissionInput& in) const;
    double rateLoadingForPeril(const IberiaInlandCommissionInput& in) const;
    std::vector<std::string> validate(const IberiaInlandCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
