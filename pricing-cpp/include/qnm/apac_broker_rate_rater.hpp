// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker rate inputs as supplied by the quoting front ends.
struct ApacBrokerRateInput {
    std::string rate_no{};
    std::string broker_ref{};
    std::string voyage_ref{};
    double tax_amount{};
    bool lien_flag{};
    std::string port_of_loading{};
    int line_count{};
    double gross_weight_kg{};
    std::string currency_code{};
};

/// ApacBrokerRateRater extracts apac broker rate so finance can reconcile.
class ApacBrokerRateRater {
public:
    explicit ApacBrokerRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerRateInput& in) const;
    double rateLoading(const ApacBrokerRateInput& in) const;
    double rateSurchargeByRoute(const ApacBrokerRateInput& in) const;
    double rateLevy(const ApacBrokerRateInput& in) const;
    double rateCommissionByAge(const ApacBrokerRateInput& in) const;
    double rateBrokerageForPeril(const ApacBrokerRateInput& in) const;
    double rateLevyByAge(const ApacBrokerRateInput& in) const;
    double rateLoadingByAge(const ApacBrokerRateInput& in) const;
    double rateLevyForPeril(const ApacBrokerRateInput& in) const;
    double rateCommissionByClass(const ApacBrokerRateInput& in) const;
    double rateSurchargeForTerm(const ApacBrokerRateInput& in) const;
    double rateExcessByRoute(const ApacBrokerRateInput& in) const;
    double rateLoadingByRoute(const ApacBrokerRateInput& in) const;
    double rateBrokerageByRoute(const ApacBrokerRateInput& in) const;
    std::vector<std::string> validate(const ApacBrokerRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
