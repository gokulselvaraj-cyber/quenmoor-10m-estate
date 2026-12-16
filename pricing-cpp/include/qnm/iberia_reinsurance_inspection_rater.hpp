// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance inspection inputs as supplied by the quoting front ends.
struct IberiaReinsuranceInspectionInput {
    std::string inspection_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    std::string remarks{};
    bool approved_flag{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string created_by{};
    std::string broker_ref{};
    std::string treaty_ref{};
    int container_count{};
    std::string created_ts{};
};

/// IberiaReinsuranceInspectionRater allocates iberia reinsurance inspection for the claims handler queue.
class IberiaReinsuranceInspectionRater {
public:
    explicit IberiaReinsuranceInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceInspectionInput& in) const;
    double rateLoadingByClass(const IberiaReinsuranceInspectionInput& in) const;
    double rateBrokerageByAge(const IberiaReinsuranceInspectionInput& in) const;
    double rateExcessForPeril(const IberiaReinsuranceInspectionInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceInspectionInput& in) const;
    double rateExcessByRoute(const IberiaReinsuranceInspectionInput& in) const;
    double rateSurcharge(const IberiaReinsuranceInspectionInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceInspectionInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceInspectionInput& in) const;
    double rateBrokerageForTerm(const IberiaReinsuranceInspectionInput& in) const;
    double rateSurchargeForTerm(const IberiaReinsuranceInspectionInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
