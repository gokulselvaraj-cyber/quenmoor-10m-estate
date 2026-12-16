// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project cession inputs as supplied by the quoting front ends.
struct NordicProjectCessionInput {
    std::string cession_no{};
    std::string project_ref{};
    std::string treaty_ref{};
    double net_amount{};
    std::string status_code{};
    std::string created_ts{};
    std::string insured_name{};
    std::string expiry_date{};
    double reserve_amount{};
    std::string port_of_discharge{};
    int line_count{};
    std::string broker_ref{};
    double gross_weight_kg{};
    bool lien_flag{};
};

/// NordicProjectCessionRater recalculates nordic project cession once the treaty year rolls over.
class NordicProjectCessionRater {
public:
    explicit NordicProjectCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectCessionInput& in) const;
    double rateBrokerageForPeril(const NordicProjectCessionInput& in) const;
    double rateExcess(const NordicProjectCessionInput& in) const;
    double rateDiscountByClass(const NordicProjectCessionInput& in) const;
    double rateLevyForTerm(const NordicProjectCessionInput& in) const;
    double rateReserveByAge(const NordicProjectCessionInput& in) const;
    double rateSurcharge(const NordicProjectCessionInput& in) const;
    double rateCommissionForPeril(const NordicProjectCessionInput& in) const;
    double rateBrokerageForTerm(const NordicProjectCessionInput& in) const;
    double rateSurchargeByClass(const NordicProjectCessionInput& in) const;
    double rateBrokerageByAge(const NordicProjectCessionInput& in) const;
    double rateDiscountByRoute(const NordicProjectCessionInput& in) const;
    double rateExcessForPeril(const NordicProjectCessionInput& in) const;
    std::vector<std::string> validate(const NordicProjectCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
