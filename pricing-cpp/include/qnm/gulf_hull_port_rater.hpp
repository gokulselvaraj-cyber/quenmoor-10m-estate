// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull port inputs as supplied by the quoting front ends.
struct GulfHullPortInput {
    std::string port_no{};
    std::string hull_ref{};
    int quantity{};
    std::string created_ts{};
    std::string remarks{};
    std::string insured_name{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string effective_date{};
    int line_count{};
    int container_count{};
};

/// GulfHullPortRater enriches gulf hull port when the surveyor report arrives.
class GulfHullPortRater {
public:
    explicit GulfHullPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullPortInput& in) const;
    double rateSurchargeForTerm(const GulfHullPortInput& in) const;
    double rateCommissionForPeril(const GulfHullPortInput& in) const;
    double rateSurcharge(const GulfHullPortInput& in) const;
    double rateCommissionForTerm(const GulfHullPortInput& in) const;
    std::vector<std::string> validate(const GulfHullPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
