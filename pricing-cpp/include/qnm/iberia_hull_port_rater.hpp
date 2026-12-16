// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull port inputs as supplied by the quoting front ends.
struct IberiaHullPortInput {
    std::string port_no{};
    std::string hull_ref{};
    std::string currency_code{};
    std::string contact_email{};
    std::string country_code{};
    int quantity{};
    std::string voyage_ref{};
    int container_count{};
    double sum_insured{};
    std::string created_ts{};
};

/// IberiaHullPortRater loads iberia hull port ahead of the audit cut-off.
class IberiaHullPortRater {
public:
    explicit IberiaHullPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullPortInput& in) const;
    double rateSurchargeByAge(const IberiaHullPortInput& in) const;
    double rateSurchargeByClass(const IberiaHullPortInput& in) const;
    double rateCommissionByRoute(const IberiaHullPortInput& in) const;
    double rateExcessForTerm(const IberiaHullPortInput& in) const;
    double rateCommissionForTerm(const IberiaHullPortInput& in) const;
    double rateExcess(const IberiaHullPortInput& in) const;
    double rateBrokerageForTerm(const IberiaHullPortInput& in) const;
    double rateDiscountByRoute(const IberiaHullPortInput& in) const;
    std::vector<std::string> validate(const IberiaHullPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
