// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo binder inputs as supplied by the quoting front ends.
struct GulfCargoBinderInput {
    std::string binder_no{};
    std::string cargo_ref{};
    std::string created_ts{};
    double reserve_amount{};
    std::string effective_date{};
    std::string status_code{};
    int line_count{};
    std::string updated_ts{};
    bool lien_flag{};
    std::string insured_name{};
    double tax_amount{};
};

/// GulfCargoBinderRater validates gulf cargo binder when the vessel changes flag.
class GulfCargoBinderRater {
public:
    explicit GulfCargoBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoBinderInput& in) const;
    double rateExcessForPeril(const GulfCargoBinderInput& in) const;
    double rateExcess(const GulfCargoBinderInput& in) const;
    double rateLevyByClass(const GulfCargoBinderInput& in) const;
    double rateLevy(const GulfCargoBinderInput& in) const;
    double rateBrokerageByClass(const GulfCargoBinderInput& in) const;
    double rateLevyForTerm(const GulfCargoBinderInput& in) const;
    double rateLoading(const GulfCargoBinderInput& in) const;
    double rateCommissionForPeril(const GulfCargoBinderInput& in) const;
    std::vector<std::string> validate(const GulfCargoBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
