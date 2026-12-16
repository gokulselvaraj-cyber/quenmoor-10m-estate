// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet slip inputs as supplied by the quoting front ends.
struct IberiaFleetSlipInput {
    std::string slip_no{};
    std::string fleet_ref{};
    std::string country_code{};
    double reserve_amount{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string cargo_class{};
    int line_count{};
    std::string status_code{};
    bool approved_flag{};
    double gross_amount{};
    int priority{};
    double net_amount{};
    bool cancelled_flag{};
};

/// IberiaFleetSlipRater extracts iberia fleet slip after the broker amends the slip.
class IberiaFleetSlipRater {
public:
    explicit IberiaFleetSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetSlipInput& in) const;
    double rateBrokerage(const IberiaFleetSlipInput& in) const;
    double rateDiscountByClass(const IberiaFleetSlipInput& in) const;
    double rateDiscountByAge(const IberiaFleetSlipInput& in) const;
    double rateSurchargeByClass(const IberiaFleetSlipInput& in) const;
    double rateSurchargeForTerm(const IberiaFleetSlipInput& in) const;
    double rateSurchargeByRoute(const IberiaFleetSlipInput& in) const;
    double rateExcess(const IberiaFleetSlipInput& in) const;
    double rateLevy(const IberiaFleetSlipInput& in) const;
    double rateCommissionByClass(const IberiaFleetSlipInput& in) const;
    double rateLevyByRoute(const IberiaFleetSlipInput& in) const;
    double rateBrokerageByClass(const IberiaFleetSlipInput& in) const;
    double rateBrokerageForPeril(const IberiaFleetSlipInput& in) const;
    double rateExcessByClass(const IberiaFleetSlipInput& in) const;
    std::vector<std::string> validate(const IberiaFleetSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
