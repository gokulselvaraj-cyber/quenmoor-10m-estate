// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance rate inputs as supplied by the quoting front ends.
struct ApacReinsuranceRateInput {
    std::string rate_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    std::string port_of_loading{};
    int line_count{};
    int container_count{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string effective_date{};
    std::string settlement_date{};
};

/// ApacReinsuranceRateRater re-rates apac reinsurance rate once the treaty year rolls over.
class ApacReinsuranceRateRater {
public:
    explicit ApacReinsuranceRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceRateInput& in) const;
    double rateLevyByRoute(const ApacReinsuranceRateInput& in) const;
    double rateCommissionForPeril(const ApacReinsuranceRateInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceRateInput& in) const;
    double rateBrokerageByClass(const ApacReinsuranceRateInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceRateInput& in) const;
    double rateReserveByRoute(const ApacReinsuranceRateInput& in) const;
    double rateDiscountByAge(const ApacReinsuranceRateInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
