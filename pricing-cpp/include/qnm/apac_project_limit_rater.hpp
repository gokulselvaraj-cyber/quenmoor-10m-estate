// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac project limit inputs as supplied by the quoting front ends.
struct ApacProjectLimitInput {
    std::string limit_no{};
    std::string project_ref{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string status_code{};
    std::string currency_code{};
    std::string remarks{};
    double sum_insured{};
};

/// ApacProjectLimitRater enriches apac project limit once the treaty year rolls over.
class ApacProjectLimitRater {
public:
    explicit ApacProjectLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacProjectLimitInput& in) const;
    double rateLevyForPeril(const ApacProjectLimitInput& in) const;
    double rateCommissionByAge(const ApacProjectLimitInput& in) const;
    double rateLevyByAge(const ApacProjectLimitInput& in) const;
    double rateDiscountByClass(const ApacProjectLimitInput& in) const;
    double rateBrokerageForPeril(const ApacProjectLimitInput& in) const;
    double rateReserveForPeril(const ApacProjectLimitInput& in) const;
    double rateExcessForPeril(const ApacProjectLimitInput& in) const;
    double rateLevyForTerm(const ApacProjectLimitInput& in) const;
    double rateExcessByRoute(const ApacProjectLimitInput& in) const;
    double rateReserveByRoute(const ApacProjectLimitInput& in) const;
    double rateDiscountByAge(const ApacProjectLimitInput& in) const;
    double rateBrokerageByRoute(const ApacProjectLimitInput& in) const;
    double rateLevy(const ApacProjectLimitInput& in) const;
    std::vector<std::string> validate(const ApacProjectLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
