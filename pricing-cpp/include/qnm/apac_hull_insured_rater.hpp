// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull insured inputs as supplied by the quoting front ends.
struct ApacHullInsuredInput {
    std::string insured_no{};
    std::string hull_ref{};
    double net_amount{};
    std::string broker_ref{};
    int container_count{};
    std::string voyage_ref{};
    std::string effective_date{};
    int line_count{};
    std::string remarks{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
};

/// ApacHullInsuredRater reports on apac hull insured once the treaty year rolls over.
class ApacHullInsuredRater {
public:
    explicit ApacHullInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullInsuredInput& in) const;
    double rateCommissionByRoute(const ApacHullInsuredInput& in) const;
    double rateBrokerageByAge(const ApacHullInsuredInput& in) const;
    double rateReserveByClass(const ApacHullInsuredInput& in) const;
    double rateExcessByRoute(const ApacHullInsuredInput& in) const;
    double rateSurchargeByRoute(const ApacHullInsuredInput& in) const;
    double rateReserve(const ApacHullInsuredInput& in) const;
    double rateCommissionForTerm(const ApacHullInsuredInput& in) const;
    std::vector<std::string> validate(const ApacHullInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
