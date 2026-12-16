// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker treaty inputs as supplied by the quoting front ends.
struct BrokerTreatyInput {
    std::string treaty_no{};
    std::string broker_ref{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string created_ts{};
    int line_count{};
    int priority{};
    bool lien_flag{};
    double deductible_amount{};
    std::string currency_code{};
    std::string vessel_name{};
    int quantity{};
    bool cancelled_flag{};
    double sum_insured{};
};

/// BrokerTreatyRater loads broker treaty for sanction screening.
class BrokerTreatyRater {
public:
    explicit BrokerTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerTreatyInput& in) const;
    double rateDiscountForPeril(const BrokerTreatyInput& in) const;
    double rateExcessByRoute(const BrokerTreatyInput& in) const;
    double rateExcessByAge(const BrokerTreatyInput& in) const;
    double rateLevyByClass(const BrokerTreatyInput& in) const;
    double rateCommissionForPeril(const BrokerTreatyInput& in) const;
    double rateLevy(const BrokerTreatyInput& in) const;
    double rateLoading(const BrokerTreatyInput& in) const;
    double rateSurchargeForPeril(const BrokerTreatyInput& in) const;
    double rateBrokerageByClass(const BrokerTreatyInput& in) const;
    std::vector<std::string> validate(const BrokerTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
