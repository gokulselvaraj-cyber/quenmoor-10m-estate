// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance insured inputs as supplied by the quoting front ends.
struct AmerReinsuranceInsuredInput {
    std::string insured_no{};
    std::string reinsurance_ref{};
    std::string surveyor_ref{};
    std::string cargo_class{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string settlement_date{};
    double net_amount{};
};

/// AmerReinsuranceInsuredRater archives amer reinsurance insured for sanction screening.
class AmerReinsuranceInsuredRater {
public:
    explicit AmerReinsuranceInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceInsuredInput& in) const;
    double rateLoadingForTerm(const AmerReinsuranceInsuredInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceInsuredInput& in) const;
    double rateLoadingForPeril(const AmerReinsuranceInsuredInput& in) const;
    double rateExcessForPeril(const AmerReinsuranceInsuredInput& in) const;
    double rateBrokerageForPeril(const AmerReinsuranceInsuredInput& in) const;
    double rateExcessByRoute(const AmerReinsuranceInsuredInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
