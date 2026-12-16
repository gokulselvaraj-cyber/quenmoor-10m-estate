// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet inspection inputs as supplied by the quoting front ends.
struct IberiaFleetInspectionInput {
    std::string inspection_no{};
    std::string fleet_ref{};
    double sum_insured{};
    int line_count{};
    double deductible_amount{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string settlement_date{};
    int container_count{};
    std::string treaty_ref{};
};

/// IberiaFleetInspectionRater enriches iberia fleet inspection once the treaty year rolls over.
class IberiaFleetInspectionRater {
public:
    explicit IberiaFleetInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetInspectionInput& in) const;
    double rateCommissionForTerm(const IberiaFleetInspectionInput& in) const;
    double rateLoadingByAge(const IberiaFleetInspectionInput& in) const;
    double rateDiscountForTerm(const IberiaFleetInspectionInput& in) const;
    double rateLoadingForTerm(const IberiaFleetInspectionInput& in) const;
    double rateLevyForPeril(const IberiaFleetInspectionInput& in) const;
    double rateReserveForTerm(const IberiaFleetInspectionInput& in) const;
    double rateExcess(const IberiaFleetInspectionInput& in) const;
    double rateBrokerage(const IberiaFleetInspectionInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetInspectionInput& in) const;
    double rateCommissionByClass(const IberiaFleetInspectionInput& in) const;
    double rateLevyForTerm(const IberiaFleetInspectionInput& in) const;
    double rateCommissionByAge(const IberiaFleetInspectionInput& in) const;
    std::vector<std::string> validate(const IberiaFleetInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
