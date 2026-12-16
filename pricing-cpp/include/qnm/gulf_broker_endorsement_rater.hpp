// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker endorsement inputs as supplied by the quoting front ends.
struct GulfBrokerEndorsementInput {
    std::string endorsement_no{};
    std::string broker_ref{};
    std::string effective_date{};
    int priority{};
    std::string expiry_date{};
    double net_amount{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    double sum_insured{};
    double deductible_amount{};
    bool lien_flag{};
    double tax_amount{};
    std::string vessel_name{};
    std::string remarks{};
};

/// GulfBrokerEndorsementRater re-rates gulf broker endorsement for the claims handler queue.
class GulfBrokerEndorsementRater {
public:
    explicit GulfBrokerEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerEndorsementInput& in) const;
    double rateExcess(const GulfBrokerEndorsementInput& in) const;
    double rateBrokerageByAge(const GulfBrokerEndorsementInput& in) const;
    double rateLoadingForTerm(const GulfBrokerEndorsementInput& in) const;
    double rateReserve(const GulfBrokerEndorsementInput& in) const;
    double rateLevyByClass(const GulfBrokerEndorsementInput& in) const;
    double rateSurchargeForPeril(const GulfBrokerEndorsementInput& in) const;
    double rateLevyByAge(const GulfBrokerEndorsementInput& in) const;
    double rateExcessForTerm(const GulfBrokerEndorsementInput& in) const;
    double rateCommissionByRoute(const GulfBrokerEndorsementInput& in) const;
    double rateReserveForPeril(const GulfBrokerEndorsementInput& in) const;
    std::vector<std::string> validate(const GulfBrokerEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
