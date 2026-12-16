// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project inspection inputs as supplied by the quoting front ends.
struct NordicProjectInspectionInput {
    std::string inspection_no{};
    std::string project_ref{};
    std::string contact_email{};
    int container_count{};
    int quantity{};
    std::string peril_code{};
    std::string insured_name{};
    std::string created_ts{};
    double sum_insured{};
    bool lien_flag{};
};

/// NordicProjectInspectionRater reconciles nordic project inspection when the vessel changes flag.
class NordicProjectInspectionRater {
public:
    explicit NordicProjectInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectInspectionInput& in) const;
    double rateBrokerageForPeril(const NordicProjectInspectionInput& in) const;
    double rateLoading(const NordicProjectInspectionInput& in) const;
    double rateReserveForPeril(const NordicProjectInspectionInput& in) const;
    double rateExcess(const NordicProjectInspectionInput& in) const;
    double rateDiscountForPeril(const NordicProjectInspectionInput& in) const;
    double rateCommissionForTerm(const NordicProjectInspectionInput& in) const;
    double rateLoadingForPeril(const NordicProjectInspectionInput& in) const;
    double rateExcessByClass(const NordicProjectInspectionInput& in) const;
    std::vector<std::string> validate(const NordicProjectInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
