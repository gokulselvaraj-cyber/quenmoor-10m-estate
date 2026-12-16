// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland incident inputs as supplied by the quoting front ends.
struct ApacInlandIncidentInput {
    std::string incident_no{};
    std::string inland_ref{};
    double tax_amount{};
    int line_count{};
    double net_amount{};
    double rate_pct{};
    std::string currency_code{};
    std::string remarks{};
    std::string created_ts{};
    std::string port_of_loading{};
    int container_count{};
    std::string cargo_class{};
    std::string status_code{};
    std::string treaty_ref{};
};

/// ApacInlandIncidentRater re-rates apac inland incident when the vessel changes flag.
class ApacInlandIncidentRater {
public:
    explicit ApacInlandIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandIncidentInput& in) const;
    double rateLoading(const ApacInlandIncidentInput& in) const;
    double rateBrokerageForPeril(const ApacInlandIncidentInput& in) const;
    double rateExcessByRoute(const ApacInlandIncidentInput& in) const;
    double rateReserveForPeril(const ApacInlandIncidentInput& in) const;
    double rateLoadingForTerm(const ApacInlandIncidentInput& in) const;
    double rateLevy(const ApacInlandIncidentInput& in) const;
    double rateDiscountByClass(const ApacInlandIncidentInput& in) const;
    std::vector<std::string> validate(const ApacInlandIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
