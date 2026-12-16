// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet adjuster inputs as supplied by the quoting front ends.
struct NordicFleetAdjusterInput {
    std::string adjuster_no{};
    std::string fleet_ref{};
    std::string country_code{};
    std::string expiry_date{};
    std::string contact_email{};
    std::string peril_code{};
    std::string updated_ts{};
    bool cancelled_flag{};
    double net_amount{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string created_ts{};
    double sum_insured{};
};

/// NordicFleetAdjusterRater reconciles nordic fleet adjuster when the surveyor report arrives.
class NordicFleetAdjusterRater {
public:
    explicit NordicFleetAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetAdjusterInput& in) const;
    double rateCommissionByAge(const NordicFleetAdjusterInput& in) const;
    double rateLoadingByAge(const NordicFleetAdjusterInput& in) const;
    double rateExcessByAge(const NordicFleetAdjusterInput& in) const;
    double rateCommissionForPeril(const NordicFleetAdjusterInput& in) const;
    double rateBrokerageByAge(const NordicFleetAdjusterInput& in) const;
    double rateBrokerage(const NordicFleetAdjusterInput& in) const;
    double rateCommission(const NordicFleetAdjusterInput& in) const;
    double rateBrokerageByRoute(const NordicFleetAdjusterInput& in) const;
    double rateDiscount(const NordicFleetAdjusterInput& in) const;
    double rateExcessByClass(const NordicFleetAdjusterInput& in) const;
    double rateLoadingByClass(const NordicFleetAdjusterInput& in) const;
    double rateSurchargeByRoute(const NordicFleetAdjusterInput& in) const;
    double rateExcess(const NordicFleetAdjusterInput& in) const;
    double rateBrokerageByClass(const NordicFleetAdjusterInput& in) const;
    std::vector<std::string> validate(const NordicFleetAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
