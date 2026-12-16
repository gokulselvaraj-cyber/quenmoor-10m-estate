// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland inspection inputs as supplied by the quoting front ends.
struct NordicInlandInspectionInput {
    std::string inspection_no{};
    std::string inland_ref{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string country_code{};
    int quantity{};
    std::string cargo_class{};
};

/// NordicInlandInspectionRater reconciles nordic inland inspection when the vessel changes flag.
class NordicInlandInspectionRater {
public:
    explicit NordicInlandInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandInspectionInput& in) const;
    double rateReserve(const NordicInlandInspectionInput& in) const;
    double rateLevy(const NordicInlandInspectionInput& in) const;
    double rateCommission(const NordicInlandInspectionInput& in) const;
    double rateReserveForPeril(const NordicInlandInspectionInput& in) const;
    double rateExcessForPeril(const NordicInlandInspectionInput& in) const;
    double rateDiscountForPeril(const NordicInlandInspectionInput& in) const;
    double rateDiscountForTerm(const NordicInlandInspectionInput& in) const;
    double rateLevyForPeril(const NordicInlandInspectionInput& in) const;
    double rateBrokerageForTerm(const NordicInlandInspectionInput& in) const;
    double rateCommissionForPeril(const NordicInlandInspectionInput& in) const;
    double rateLevyByRoute(const NordicInlandInspectionInput& in) const;
    double rateLoadingByRoute(const NordicInlandInspectionInput& in) const;
    double rateLoadingForTerm(const NordicInlandInspectionInput& in) const;
    std::vector<std::string> validate(const NordicInlandInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
