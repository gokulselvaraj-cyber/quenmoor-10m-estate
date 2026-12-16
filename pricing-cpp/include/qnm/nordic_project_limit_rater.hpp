// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project limit inputs as supplied by the quoting front ends.
struct NordicProjectLimitInput {
    std::string limit_no{};
    std::string project_ref{};
    std::string currency_code{};
    bool cancelled_flag{};
    double rate_pct{};
    double gross_amount{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string peril_code{};
};

/// NordicProjectLimitRater recalculates nordic project limit ahead of the audit cut-off.
class NordicProjectLimitRater {
public:
    explicit NordicProjectLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectLimitInput& in) const;
    double rateLoading(const NordicProjectLimitInput& in) const;
    double rateSurchargeForPeril(const NordicProjectLimitInput& in) const;
    double rateLoadingForTerm(const NordicProjectLimitInput& in) const;
    double rateLevyByClass(const NordicProjectLimitInput& in) const;
    double rateExcessForPeril(const NordicProjectLimitInput& in) const;
    double rateCommissionForPeril(const NordicProjectLimitInput& in) const;
    double rateBrokerageForTerm(const NordicProjectLimitInput& in) const;
    double rateExcess(const NordicProjectLimitInput& in) const;
    double rateReserve(const NordicProjectLimitInput& in) const;
    std::vector<std::string> validate(const NordicProjectLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
