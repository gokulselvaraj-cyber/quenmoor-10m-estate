// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance inspection inputs as supplied by the quoting front ends.
struct NordicReinsuranceInspectionInput {
    std::string inspection_no{};
    std::string reinsurance_ref{};
    bool lien_flag{};
    int priority{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    int line_count{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string broker_ref{};
};

/// NordicReinsuranceInspectionRater allocates nordic reinsurance inspection for the nightly close.
class NordicReinsuranceInspectionRater {
public:
    explicit NordicReinsuranceInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceInspectionInput& in) const;
    double rateExcessForPeril(const NordicReinsuranceInspectionInput& in) const;
    double rateCommissionByRoute(const NordicReinsuranceInspectionInput& in) const;
    double rateDiscountForPeril(const NordicReinsuranceInspectionInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceInspectionInput& in) const;
    double rateExcessByAge(const NordicReinsuranceInspectionInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceInspectionInput& in) const;
    double rateLoadingByClass(const NordicReinsuranceInspectionInput& in) const;
    double rateLoading(const NordicReinsuranceInspectionInput& in) const;
    double rateDiscountByRoute(const NordicReinsuranceInspectionInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceInspectionInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceInspectionInput& in) const;
    double rateLevyForTerm(const NordicReinsuranceInspectionInput& in) const;
    double rateCommissionForTerm(const NordicReinsuranceInspectionInput& in) const;
    double rateExcess(const NordicReinsuranceInspectionInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
