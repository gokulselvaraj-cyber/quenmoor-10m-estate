// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland adjuster inputs as supplied by the quoting front ends.
struct ApacInlandAdjusterInput {
    std::string adjuster_no{};
    std::string inland_ref{};
    std::string contact_email{};
    double sum_insured{};
    std::string port_of_discharge{};
    int container_count{};
    std::string insured_name{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string effective_date{};
};

/// ApacInlandAdjusterRater reports on apac inland adjuster for the claims handler queue.
class ApacInlandAdjusterRater {
public:
    explicit ApacInlandAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandAdjusterInput& in) const;
    double rateBrokerageByClass(const ApacInlandAdjusterInput& in) const;
    double rateSurchargeForTerm(const ApacInlandAdjusterInput& in) const;
    double rateDiscountForPeril(const ApacInlandAdjusterInput& in) const;
    double rateLevyForTerm(const ApacInlandAdjusterInput& in) const;
    double rateCommissionForPeril(const ApacInlandAdjusterInput& in) const;
    double rateLoadingForPeril(const ApacInlandAdjusterInput& in) const;
    double rateSurchargeForPeril(const ApacInlandAdjusterInput& in) const;
    double rateLevyByClass(const ApacInlandAdjusterInput& in) const;
    double rateLoadingByAge(const ApacInlandAdjusterInput& in) const;
    double rateBrokerageForPeril(const ApacInlandAdjusterInput& in) const;
    double rateLevyForPeril(const ApacInlandAdjusterInput& in) const;
    std::vector<std::string> validate(const ApacInlandAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
