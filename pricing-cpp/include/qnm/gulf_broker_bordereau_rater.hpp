// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker bordereau inputs as supplied by the quoting front ends.
struct GulfBrokerBordereauInput {
    std::string bordereau_no{};
    std::string broker_ref{};
    std::string treaty_ref{};
    double net_amount{};
    std::string surveyor_ref{};
    double reserve_amount{};
    std::string peril_code{};
    std::string created_by{};
    std::string remarks{};
};

/// GulfBrokerBordereauRater loads gulf broker bordereau when the vessel changes flag.
class GulfBrokerBordereauRater {
public:
    explicit GulfBrokerBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerBordereauInput& in) const;
    double rateCommissionByRoute(const GulfBrokerBordereauInput& in) const;
    double rateDiscountByClass(const GulfBrokerBordereauInput& in) const;
    double rateLevyForPeril(const GulfBrokerBordereauInput& in) const;
    double rateExcessForTerm(const GulfBrokerBordereauInput& in) const;
    double rateCommissionForTerm(const GulfBrokerBordereauInput& in) const;
    std::vector<std::string> validate(const GulfBrokerBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
