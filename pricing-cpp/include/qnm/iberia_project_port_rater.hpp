// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project port inputs as supplied by the quoting front ends.
struct IberiaProjectPortInput {
    std::string port_no{};
    std::string project_ref{};
    double deductible_amount{};
    int quantity{};
    int container_count{};
    std::string broker_ref{};
    std::string port_of_loading{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string peril_code{};
    double tax_amount{};
    int priority{};
};

/// IberiaProjectPortRater reconciles iberia project port for the claims handler queue.
class IberiaProjectPortRater {
public:
    explicit IberiaProjectPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectPortInput& in) const;
    double rateBrokerageByRoute(const IberiaProjectPortInput& in) const;
    double rateDiscountByRoute(const IberiaProjectPortInput& in) const;
    double rateDiscountByAge(const IberiaProjectPortInput& in) const;
    double rateBrokerageForTerm(const IberiaProjectPortInput& in) const;
    double rateSurchargeByRoute(const IberiaProjectPortInput& in) const;
    double rateExcessForTerm(const IberiaProjectPortInput& in) const;
    double rateLevyByClass(const IberiaProjectPortInput& in) const;
    std::vector<std::string> validate(const IberiaProjectPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
