// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance excess inputs as supplied by the quoting front ends.
struct IberiaReinsuranceExcessInput {
    std::string excess_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    std::string remarks{};
    std::string vessel_name{};
    std::string status_code{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string voyage_ref{};
    bool approved_flag{};
};

/// IberiaReinsuranceExcessRater allocates iberia reinsurance excess for the quarter-end accrual.
class IberiaReinsuranceExcessRater {
public:
    explicit IberiaReinsuranceExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceExcessInput& in) const;
    double rateLoadingForTerm(const IberiaReinsuranceExcessInput& in) const;
    double rateBrokerageByRoute(const IberiaReinsuranceExcessInput& in) const;
    double rateLevyByAge(const IberiaReinsuranceExcessInput& in) const;
    double rateLevyForPeril(const IberiaReinsuranceExcessInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceExcessInput& in) const;
    double rateSurchargeByAge(const IberiaReinsuranceExcessInput& in) const;
    double rateDiscountByClass(const IberiaReinsuranceExcessInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
