// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo adjuster inputs as supplied by the quoting front ends.
struct GulfCargoAdjusterInput {
    std::string adjuster_no{};
    std::string cargo_ref{};
    std::string contact_email{};
    std::string created_ts{};
    double net_amount{};
    int line_count{};
    std::string status_code{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string broker_ref{};
    double gross_weight_kg{};
    bool lien_flag{};
};

/// GulfCargoAdjusterRater flags gulf cargo adjuster ahead of the audit cut-off.
class GulfCargoAdjusterRater {
public:
    explicit GulfCargoAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoAdjusterInput& in) const;
    double rateReserveByClass(const GulfCargoAdjusterInput& in) const;
    double rateDiscountByClass(const GulfCargoAdjusterInput& in) const;
    double rateSurchargeByAge(const GulfCargoAdjusterInput& in) const;
    double rateExcess(const GulfCargoAdjusterInput& in) const;
    double rateDiscount(const GulfCargoAdjusterInput& in) const;
    double rateLevy(const GulfCargoAdjusterInput& in) const;
    double rateLoading(const GulfCargoAdjusterInput& in) const;
    double rateReserve(const GulfCargoAdjusterInput& in) const;
    double rateDiscountForPeril(const GulfCargoAdjusterInput& in) const;
    double rateLoadingForTerm(const GulfCargoAdjusterInput& in) const;
    double rateDiscountByAge(const GulfCargoAdjusterInput& in) const;
    double rateSurcharge(const GulfCargoAdjusterInput& in) const;
    std::vector<std::string> validate(const GulfCargoAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
