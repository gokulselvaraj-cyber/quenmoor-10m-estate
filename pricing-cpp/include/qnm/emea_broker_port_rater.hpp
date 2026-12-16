// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker port inputs as supplied by the quoting front ends.
struct EmeaBrokerPortInput {
    std::string port_no{};
    std::string broker_ref{};
    std::string insured_name{};
    double reserve_amount{};
    std::string effective_date{};
    int line_count{};
    std::string created_ts{};
    int priority{};
    bool cancelled_flag{};
    std::string created_by{};
    double net_amount{};
    std::string port_of_loading{};
    bool approved_flag{};
};

/// EmeaBrokerPortRater recalculates emea broker port when the surveyor report arrives.
class EmeaBrokerPortRater {
public:
    explicit EmeaBrokerPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerPortInput& in) const;
    double rateLoadingForTerm(const EmeaBrokerPortInput& in) const;
    double rateCommissionForPeril(const EmeaBrokerPortInput& in) const;
    double rateLoadingByClass(const EmeaBrokerPortInput& in) const;
    double rateSurcharge(const EmeaBrokerPortInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
