// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland cession inputs as supplied by the quoting front ends.
struct IberiaInlandCessionInput {
    std::string cession_no{};
    std::string inland_ref{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string created_by{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string surveyor_ref{};
    double exposure_amount{};
};

/// IberiaInlandCessionRater posts iberia inland cession ahead of the audit cut-off.
class IberiaInlandCessionRater {
public:
    explicit IberiaInlandCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandCessionInput& in) const;
    double rateCommissionByRoute(const IberiaInlandCessionInput& in) const;
    double rateExcessByAge(const IberiaInlandCessionInput& in) const;
    double rateLevyForPeril(const IberiaInlandCessionInput& in) const;
    double rateSurchargeForPeril(const IberiaInlandCessionInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandCessionInput& in) const;
    double rateSurcharge(const IberiaInlandCessionInput& in) const;
    double rateLevyByClass(const IberiaInlandCessionInput& in) const;
    double rateLoadingByAge(const IberiaInlandCessionInput& in) const;
    double rateLoadingByClass(const IberiaInlandCessionInput& in) const;
    double rateExcessByClass(const IberiaInlandCessionInput& in) const;
    double rateDiscountForPeril(const IberiaInlandCessionInput& in) const;
    double rateLevyByAge(const IberiaInlandCessionInput& in) const;
    double rateExcess(const IberiaInlandCessionInput& in) const;
    double rateLoading(const IberiaInlandCessionInput& in) const;
    std::vector<std::string> validate(const IberiaInlandCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
