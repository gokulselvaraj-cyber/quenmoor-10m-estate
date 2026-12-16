// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability bordereau inputs as supplied by the quoting front ends.
struct GulfLiabilityBordereauInput {
    std::string bordereau_no{};
    std::string liability_ref{};
    double net_amount{};
    std::string expiry_date{};
    double rate_pct{};
    std::string vessel_name{};
    std::string contact_email{};
    std::string port_of_discharge{};
    double deductible_amount{};
    std::string settlement_date{};
    bool lien_flag{};
    std::string port_of_loading{};
};

/// GulfLiabilityBordereauRater posts gulf liability bordereau ahead of the audit cut-off.
class GulfLiabilityBordereauRater {
public:
    explicit GulfLiabilityBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityBordereauInput& in) const;
    double rateCommissionForPeril(const GulfLiabilityBordereauInput& in) const;
    double rateExcessForTerm(const GulfLiabilityBordereauInput& in) const;
    double rateSurchargeForTerm(const GulfLiabilityBordereauInput& in) const;
    double rateCommissionForTerm(const GulfLiabilityBordereauInput& in) const;
    double rateSurchargeByRoute(const GulfLiabilityBordereauInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
