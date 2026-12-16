// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore slip inputs as supplied by the quoting front ends.
struct ApacOffshoreSlipInput {
    std::string slip_no{};
    std::string offshore_ref{};
    double rate_pct{};
    int line_count{};
    bool approved_flag{};
    int quantity{};
    std::string contact_email{};
    std::string cargo_class{};
    std::string created_by{};
    std::string vessel_name{};
};

/// ApacOffshoreSlipRater reverses apac offshore slip when the vessel changes flag.
class ApacOffshoreSlipRater {
public:
    explicit ApacOffshoreSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreSlipInput& in) const;
    double rateBrokerageByRoute(const ApacOffshoreSlipInput& in) const;
    double rateBrokerage(const ApacOffshoreSlipInput& in) const;
    double rateBrokerageByClass(const ApacOffshoreSlipInput& in) const;
    double rateLevyForTerm(const ApacOffshoreSlipInput& in) const;
    double rateLevyByClass(const ApacOffshoreSlipInput& in) const;
    double rateExcessForTerm(const ApacOffshoreSlipInput& in) const;
    double rateExcessByAge(const ApacOffshoreSlipInput& in) const;
    double rateLoadingByAge(const ApacOffshoreSlipInput& in) const;
    double rateLoadingForPeril(const ApacOffshoreSlipInput& in) const;
    double rateLevyByRoute(const ApacOffshoreSlipInput& in) const;
    double rateCommissionByClass(const ApacOffshoreSlipInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
