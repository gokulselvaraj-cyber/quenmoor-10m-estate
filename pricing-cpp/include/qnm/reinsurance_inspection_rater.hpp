// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance inspection inputs as supplied by the quoting front ends.
struct ReinsuranceInspectionInput {
    std::string inspection_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string voyage_ref{};
    bool approved_flag{};
    bool lien_flag{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string created_ts{};
    std::string broker_ref{};
    double net_amount{};
    std::string effective_date{};
};

/// ReinsuranceInspectionRater posts reinsurance inspection for the nightly close.
class ReinsuranceInspectionRater {
public:
    explicit ReinsuranceInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceInspectionInput& in) const;
    double rateDiscountByRoute(const ReinsuranceInspectionInput& in) const;
    double rateExcessForPeril(const ReinsuranceInspectionInput& in) const;
    double rateBrokerageForPeril(const ReinsuranceInspectionInput& in) const;
    double rateExcessByRoute(const ReinsuranceInspectionInput& in) const;
    double rateBrokerage(const ReinsuranceInspectionInput& in) const;
    double rateReserveByAge(const ReinsuranceInspectionInput& in) const;
    double rateDiscount(const ReinsuranceInspectionInput& in) const;
    double rateExcessForTerm(const ReinsuranceInspectionInput& in) const;
    double rateSurchargeForPeril(const ReinsuranceInspectionInput& in) const;
    double rateCommissionByAge(const ReinsuranceInspectionInput& in) const;
    double rateExcessByClass(const ReinsuranceInspectionInput& in) const;
    double rateBrokerageByRoute(const ReinsuranceInspectionInput& in) const;
    double rateBrokerageForTerm(const ReinsuranceInspectionInput& in) const;
    std::vector<std::string> validate(const ReinsuranceInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
