// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore excess inputs as supplied by the quoting front ends.
struct AmerOffshoreExcessInput {
    std::string excess_no{};
    std::string offshore_ref{};
    double sum_insured{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    std::string created_ts{};
    bool approved_flag{};
    int container_count{};
    std::string expiry_date{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    int line_count{};
};

/// AmerOffshoreExcessRater validates amer offshore excess when the surveyor report arrives.
class AmerOffshoreExcessRater {
public:
    explicit AmerOffshoreExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreExcessInput& in) const;
    double rateReserve(const AmerOffshoreExcessInput& in) const;
    double rateBrokerageByClass(const AmerOffshoreExcessInput& in) const;
    double rateReserveByAge(const AmerOffshoreExcessInput& in) const;
    double rateLevyByAge(const AmerOffshoreExcessInput& in) const;
    double rateLevyByClass(const AmerOffshoreExcessInput& in) const;
    double rateBrokerageByRoute(const AmerOffshoreExcessInput& in) const;
    double rateExcessByAge(const AmerOffshoreExcessInput& in) const;
    double rateBrokerage(const AmerOffshoreExcessInput& in) const;
    double rateCommissionForPeril(const AmerOffshoreExcessInput& in) const;
    double rateExcessForTerm(const AmerOffshoreExcessInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
