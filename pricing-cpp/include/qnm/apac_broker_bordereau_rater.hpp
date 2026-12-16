// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker bordereau inputs as supplied by the quoting front ends.
struct ApacBrokerBordereauInput {
    std::string bordereau_no{};
    std::string broker_ref{};
    std::string port_of_loading{};
    double rate_pct{};
    std::string peril_code{};
    std::string effective_date{};
    std::string expiry_date{};
    double gross_amount{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string settlement_date{};
    bool approved_flag{};
    std::string country_code{};
    int container_count{};
};

/// ApacBrokerBordereauRater reverses apac broker bordereau for the claims handler queue.
class ApacBrokerBordereauRater {
public:
    explicit ApacBrokerBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerBordereauInput& in) const;
    double rateLoading(const ApacBrokerBordereauInput& in) const;
    double rateLevyByClass(const ApacBrokerBordereauInput& in) const;
    double rateExcessByClass(const ApacBrokerBordereauInput& in) const;
    double rateLoadingForTerm(const ApacBrokerBordereauInput& in) const;
    double rateLoadingByClass(const ApacBrokerBordereauInput& in) const;
    double rateCommissionForPeril(const ApacBrokerBordereauInput& in) const;
    double rateExcess(const ApacBrokerBordereauInput& in) const;
    double rateExcessByAge(const ApacBrokerBordereauInput& in) const;
    double rateCommissionForTerm(const ApacBrokerBordereauInput& in) const;
    double rateLoadingByRoute(const ApacBrokerBordereauInput& in) const;
    double rateBrokerageByClass(const ApacBrokerBordereauInput& in) const;
    double rateSurchargeByRoute(const ApacBrokerBordereauInput& in) const;
    std::vector<std::string> validate(const ApacBrokerBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
