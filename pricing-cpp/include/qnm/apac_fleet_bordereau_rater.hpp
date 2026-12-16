// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet bordereau inputs as supplied by the quoting front ends.
struct ApacFleetBordereauInput {
    std::string bordereau_no{};
    std::string fleet_ref{};
    bool cancelled_flag{};
    std::string currency_code{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    double rate_pct{};
    double net_amount{};
    std::string remarks{};
    std::string country_code{};
    std::string voyage_ref{};
    int line_count{};
    double sum_insured{};
};

/// ApacFleetBordereauRater approves apac fleet bordereau once the treaty year rolls over.
class ApacFleetBordereauRater {
public:
    explicit ApacFleetBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetBordereauInput& in) const;
    double rateSurchargeByClass(const ApacFleetBordereauInput& in) const;
    double rateLoadingForTerm(const ApacFleetBordereauInput& in) const;
    double rateReserveByClass(const ApacFleetBordereauInput& in) const;
    double rateReserveForPeril(const ApacFleetBordereauInput& in) const;
    double rateBrokerageByAge(const ApacFleetBordereauInput& in) const;
    double rateReserveForTerm(const ApacFleetBordereauInput& in) const;
    double rateDiscountByAge(const ApacFleetBordereauInput& in) const;
    double rateExcessByRoute(const ApacFleetBordereauInput& in) const;
    std::vector<std::string> validate(const ApacFleetBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
