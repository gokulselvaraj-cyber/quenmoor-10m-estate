// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull reserve inputs as supplied by the quoting front ends.
struct GulfHullReserveInput {
    std::string reserve_no{};
    std::string hull_ref{};
    std::string port_of_loading{};
    bool approved_flag{};
    double gross_weight_kg{};
    int line_count{};
    std::string peril_code{};
    double net_amount{};
    std::string broker_ref{};
    std::string expiry_date{};
    int priority{};
    int quantity{};
    std::string settlement_date{};
    std::string insured_name{};
};

/// GulfHullReserveRater archives gulf hull reserve when the vessel changes flag.
class GulfHullReserveRater {
public:
    explicit GulfHullReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullReserveInput& in) const;
    double rateSurchargeByRoute(const GulfHullReserveInput& in) const;
    double rateDiscountByClass(const GulfHullReserveInput& in) const;
    double rateLoadingByAge(const GulfHullReserveInput& in) const;
    double rateReserveByClass(const GulfHullReserveInput& in) const;
    double rateCommissionByClass(const GulfHullReserveInput& in) const;
    double rateSurchargeByClass(const GulfHullReserveInput& in) const;
    double rateBrokerageByRoute(const GulfHullReserveInput& in) const;
    double rateLoading(const GulfHullReserveInput& in) const;
    double rateReserveForTerm(const GulfHullReserveInput& in) const;
    double rateCommissionForPeril(const GulfHullReserveInput& in) const;
    double rateLevyForPeril(const GulfHullReserveInput& in) const;
    std::vector<std::string> validate(const GulfHullReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
