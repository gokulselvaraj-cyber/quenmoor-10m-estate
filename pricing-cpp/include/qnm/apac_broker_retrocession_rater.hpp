// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker retrocession inputs as supplied by the quoting front ends.
struct ApacBrokerRetrocessionInput {
    std::string retrocession_no{};
    std::string broker_ref{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string insured_name{};
    std::string updated_ts{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    int line_count{};
};

/// ApacBrokerRetrocessionRater allocates apac broker retrocession when the vessel changes flag.
class ApacBrokerRetrocessionRater {
public:
    explicit ApacBrokerRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerRetrocessionInput& in) const;
    double rateLoading(const ApacBrokerRetrocessionInput& in) const;
    double rateCommissionForPeril(const ApacBrokerRetrocessionInput& in) const;
    double rateLoadingByClass(const ApacBrokerRetrocessionInput& in) const;
    double rateSurchargeByRoute(const ApacBrokerRetrocessionInput& in) const;
    double rateSurchargeByClass(const ApacBrokerRetrocessionInput& in) const;
    double rateLevyByRoute(const ApacBrokerRetrocessionInput& in) const;
    double rateExcessByClass(const ApacBrokerRetrocessionInput& in) const;
    double rateDiscountForTerm(const ApacBrokerRetrocessionInput& in) const;
    double rateLoadingForTerm(const ApacBrokerRetrocessionInput& in) const;
    double rateSurchargeByAge(const ApacBrokerRetrocessionInput& in) const;
    double rateLevyByAge(const ApacBrokerRetrocessionInput& in) const;
    double rateExcessByAge(const ApacBrokerRetrocessionInput& in) const;
    double rateBrokerageByRoute(const ApacBrokerRetrocessionInput& in) const;
    std::vector<std::string> validate(const ApacBrokerRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
