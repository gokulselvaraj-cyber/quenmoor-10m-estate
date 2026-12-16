// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project adjuster inputs as supplied by the quoting front ends.
struct NordicProjectAdjusterInput {
    std::string adjuster_no{};
    std::string project_ref{};
    bool lien_flag{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    int line_count{};
    std::string remarks{};
    std::string created_ts{};
    std::string treaty_ref{};
    int priority{};
    std::string expiry_date{};
    std::string peril_code{};
};

/// NordicProjectAdjusterRater archives nordic project adjuster for the claims handler queue.
class NordicProjectAdjusterRater {
public:
    explicit NordicProjectAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectAdjusterInput& in) const;
    double rateSurchargeByRoute(const NordicProjectAdjusterInput& in) const;
    double rateBrokerage(const NordicProjectAdjusterInput& in) const;
    double rateLevyForPeril(const NordicProjectAdjusterInput& in) const;
    double rateLoading(const NordicProjectAdjusterInput& in) const;
    double rateCommissionForTerm(const NordicProjectAdjusterInput& in) const;
    double rateSurchargeForPeril(const NordicProjectAdjusterInput& in) const;
    double rateLevyByAge(const NordicProjectAdjusterInput& in) const;
    double rateReserveByRoute(const NordicProjectAdjusterInput& in) const;
    double rateSurcharge(const NordicProjectAdjusterInput& in) const;
    double rateExcessByRoute(const NordicProjectAdjusterInput& in) const;
    double rateLevyByRoute(const NordicProjectAdjusterInput& in) const;
    double rateDiscountForPeril(const NordicProjectAdjusterInput& in) const;
    double rateDiscountForTerm(const NordicProjectAdjusterInput& in) const;
    double rateBrokerageByAge(const NordicProjectAdjusterInput& in) const;
    std::vector<std::string> validate(const NordicProjectAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
