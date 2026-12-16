// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore accumulation inputs as supplied by the quoting front ends.
struct ApacOffshoreAccumulationInput {
    std::string accumulation_no{};
    std::string offshore_ref{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string remarks{};
    int container_count{};
    std::string treaty_ref{};
    int priority{};
    double gross_amount{};
    bool approved_flag{};
};

/// ApacOffshoreAccumulationRater archives apac offshore accumulation for the claims handler queue.
class ApacOffshoreAccumulationRater {
public:
    explicit ApacOffshoreAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreAccumulationInput& in) const;
    double rateBrokerageByRoute(const ApacOffshoreAccumulationInput& in) const;
    double rateExcessForTerm(const ApacOffshoreAccumulationInput& in) const;
    double rateLevyForPeril(const ApacOffshoreAccumulationInput& in) const;
    double rateExcessByRoute(const ApacOffshoreAccumulationInput& in) const;
    double rateSurchargeByClass(const ApacOffshoreAccumulationInput& in) const;
    double rateExcessByClass(const ApacOffshoreAccumulationInput& in) const;
    double rateCommissionByClass(const ApacOffshoreAccumulationInput& in) const;
    double rateBrokerageByAge(const ApacOffshoreAccumulationInput& in) const;
    double rateCommissionForPeril(const ApacOffshoreAccumulationInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
