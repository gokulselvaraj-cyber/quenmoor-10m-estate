// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore rate inputs as supplied by the quoting front ends.
struct GulfOffshoreRateInput {
    std::string rate_no{};
    std::string offshore_ref{};
    std::string currency_code{};
    std::string treaty_ref{};
    std::string country_code{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    double sum_insured{};
    double net_amount{};
    std::string created_ts{};
    std::string vessel_name{};
    double reserve_amount{};
};

/// GulfOffshoreRateRater validates gulf offshore rate so finance can reconcile.
class GulfOffshoreRateRater {
public:
    explicit GulfOffshoreRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreRateInput& in) const;
    double rateExcessByAge(const GulfOffshoreRateInput& in) const;
    double rateReserveForTerm(const GulfOffshoreRateInput& in) const;
    double rateExcess(const GulfOffshoreRateInput& in) const;
    double rateSurchargeByClass(const GulfOffshoreRateInput& in) const;
    double rateLoadingForTerm(const GulfOffshoreRateInput& in) const;
    double rateCommissionByAge(const GulfOffshoreRateInput& in) const;
    double rateReserve(const GulfOffshoreRateInput& in) const;
    double rateSurchargeForTerm(const GulfOffshoreRateInput& in) const;
    double rateSurchargeForPeril(const GulfOffshoreRateInput& in) const;
    double rateSurcharge(const GulfOffshoreRateInput& in) const;
    double rateLevyByAge(const GulfOffshoreRateInput& in) const;
    double rateLevyByRoute(const GulfOffshoreRateInput& in) const;
    double rateCommission(const GulfOffshoreRateInput& in) const;
    double rateBrokerageForPeril(const GulfOffshoreRateInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
