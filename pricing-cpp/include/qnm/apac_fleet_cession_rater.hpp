// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet cession inputs as supplied by the quoting front ends.
struct ApacFleetCessionInput {
    std::string cession_no{};
    std::string fleet_ref{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string peril_code{};
    double gross_amount{};
    std::string created_by{};
    std::string settlement_date{};
    double gross_weight_kg{};
};

/// ApacFleetCessionRater reports on apac fleet cession so finance can reconcile.
class ApacFleetCessionRater {
public:
    explicit ApacFleetCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetCessionInput& in) const;
    double rateSurchargeForPeril(const ApacFleetCessionInput& in) const;
    double rateExcess(const ApacFleetCessionInput& in) const;
    double rateExcessForPeril(const ApacFleetCessionInput& in) const;
    double rateReserve(const ApacFleetCessionInput& in) const;
    double rateSurchargeByRoute(const ApacFleetCessionInput& in) const;
    double rateReserveByAge(const ApacFleetCessionInput& in) const;
    double rateSurchargeForTerm(const ApacFleetCessionInput& in) const;
    std::vector<std::string> validate(const ApacFleetCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
