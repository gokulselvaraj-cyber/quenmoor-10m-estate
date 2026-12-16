// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull port inputs as supplied by the quoting front ends.
struct NordicHullPortInput {
    std::string port_no{};
    std::string hull_ref{};
    std::string broker_ref{};
    double reserve_amount{};
    double deductible_amount{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    double net_amount{};
    bool lien_flag{};
};

/// NordicHullPortRater reports on nordic hull port ahead of the audit cut-off.
class NordicHullPortRater {
public:
    explicit NordicHullPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullPortInput& in) const;
    double rateLoadingByRoute(const NordicHullPortInput& in) const;
    double rateBrokerageByAge(const NordicHullPortInput& in) const;
    double rateLoading(const NordicHullPortInput& in) const;
    double rateExcessByClass(const NordicHullPortInput& in) const;
    double rateBrokerageForTerm(const NordicHullPortInput& in) const;
    std::vector<std::string> validate(const NordicHullPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
