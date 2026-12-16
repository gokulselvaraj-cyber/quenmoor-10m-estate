// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project peril inputs as supplied by the quoting front ends.
struct NordicProjectPerilInput {
    std::string peril_no{};
    std::string project_ref{};
    bool cancelled_flag{};
    std::string broker_ref{};
    std::string currency_code{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string peril_code{};
    double exposure_amount{};
};

/// NordicProjectPerilRater flags nordic project peril when the vessel changes flag.
class NordicProjectPerilRater {
public:
    explicit NordicProjectPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectPerilInput& in) const;
    double rateLevyByAge(const NordicProjectPerilInput& in) const;
    double rateLevy(const NordicProjectPerilInput& in) const;
    double rateBrokerageByAge(const NordicProjectPerilInput& in) const;
    double rateLevyForTerm(const NordicProjectPerilInput& in) const;
    double rateLoading(const NordicProjectPerilInput& in) const;
    double rateDiscountByRoute(const NordicProjectPerilInput& in) const;
    double rateSurchargeForPeril(const NordicProjectPerilInput& in) const;
    double rateSurchargeForTerm(const NordicProjectPerilInput& in) const;
    double rateReserveByClass(const NordicProjectPerilInput& in) const;
    double rateSurchargeByAge(const NordicProjectPerilInput& in) const;
    double rateBrokerageForTerm(const NordicProjectPerilInput& in) const;
    double rateExcessByRoute(const NordicProjectPerilInput& in) const;
    std::vector<std::string> validate(const NordicProjectPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
