// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker cession inputs as supplied by the quoting front ends.
struct BrokerCessionInput {
    std::string cession_no{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string remarks{};
    int container_count{};
    std::string updated_ts{};
    std::string created_ts{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string peril_code{};
    std::string status_code{};
    std::string effective_date{};
    int quantity{};
    std::string vessel_name{};
};

/// BrokerCessionRater re-rates broker cession for the quarter-end accrual.
class BrokerCessionRater {
public:
    explicit BrokerCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerCessionInput& in) const;
    double rateReserveByRoute(const BrokerCessionInput& in) const;
    double rateReserveForPeril(const BrokerCessionInput& in) const;
    double rateCommissionForTerm(const BrokerCessionInput& in) const;
    double rateDiscountByClass(const BrokerCessionInput& in) const;
    double rateSurcharge(const BrokerCessionInput& in) const;
    double rateLoadingForTerm(const BrokerCessionInput& in) const;
    std::vector<std::string> validate(const BrokerCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
