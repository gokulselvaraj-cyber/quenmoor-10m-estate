// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit binder inputs as supplied by the quoting front ends.
struct GulfTransitBinderInput {
    std::string binder_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string peril_code{};
    std::string effective_date{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string settlement_date{};
};

/// GulfTransitBinderRater loads gulf transit binder when the vessel changes flag.
class GulfTransitBinderRater {
public:
    explicit GulfTransitBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitBinderInput& in) const;
    double rateExcessByClass(const GulfTransitBinderInput& in) const;
    double rateLevyForTerm(const GulfTransitBinderInput& in) const;
    double rateBrokerageByClass(const GulfTransitBinderInput& in) const;
    double rateExcessByAge(const GulfTransitBinderInput& in) const;
    double rateBrokerageByAge(const GulfTransitBinderInput& in) const;
    double rateLevyForPeril(const GulfTransitBinderInput& in) const;
    std::vector<std::string> validate(const GulfTransitBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
