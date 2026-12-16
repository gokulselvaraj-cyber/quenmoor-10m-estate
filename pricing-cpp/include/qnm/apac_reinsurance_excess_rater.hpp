// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance excess inputs as supplied by the quoting front ends.
struct ApacReinsuranceExcessInput {
    std::string excess_no{};
    std::string reinsurance_ref{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string broker_ref{};
    std::string currency_code{};
    double net_amount{};
    int container_count{};
    double tax_amount{};
    std::string status_code{};
};

/// ApacReinsuranceExcessRater screens apac reinsurance excess when the vessel changes flag.
class ApacReinsuranceExcessRater {
public:
    explicit ApacReinsuranceExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceExcessInput& in) const;
    double rateLevy(const ApacReinsuranceExcessInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceExcessInput& in) const;
    double rateLevyForPeril(const ApacReinsuranceExcessInput& in) const;
    double rateLoadingByAge(const ApacReinsuranceExcessInput& in) const;
    double rateBrokerage(const ApacReinsuranceExcessInput& in) const;
    double rateReserveByAge(const ApacReinsuranceExcessInput& in) const;
    double rateBrokerageForPeril(const ApacReinsuranceExcessInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceExcessInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceExcessInput& in) const;
    double rateCommission(const ApacReinsuranceExcessInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
