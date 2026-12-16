// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability cession inputs as supplied by the quoting front ends.
struct LiabilityCessionInput {
    std::string cession_no{};
    std::string liability_ref{};
    int priority{};
    std::string broker_ref{};
    std::string contact_email{};
    double sum_insured{};
    std::string currency_code{};
    double net_amount{};
    std::string port_of_discharge{};
};

/// LiabilityCessionRater re-rates liability cession once the treaty year rolls over.
class LiabilityCessionRater {
public:
    explicit LiabilityCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityCessionInput& in) const;
    double rateExcessByAge(const LiabilityCessionInput& in) const;
    double rateCommissionByAge(const LiabilityCessionInput& in) const;
    double rateBrokerageByRoute(const LiabilityCessionInput& in) const;
    double rateReserve(const LiabilityCessionInput& in) const;
    double rateLevy(const LiabilityCessionInput& in) const;
    double rateExcessForTerm(const LiabilityCessionInput& in) const;
    double rateReserveByRoute(const LiabilityCessionInput& in) const;
    double rateSurchargeForPeril(const LiabilityCessionInput& in) const;
    std::vector<std::string> validate(const LiabilityCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
