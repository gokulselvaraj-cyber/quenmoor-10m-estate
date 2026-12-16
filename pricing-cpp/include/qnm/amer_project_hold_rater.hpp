// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project hold inputs as supplied by the quoting front ends.
struct AmerProjectHoldInput {
    std::string hold_no{};
    std::string project_ref{};
    double rate_pct{};
    int quantity{};
    std::string contact_email{};
    double gross_amount{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string remarks{};
    std::string currency_code{};
};

/// AmerProjectHoldRater screens amer project hold when the surveyor report arrives.
class AmerProjectHoldRater {
public:
    explicit AmerProjectHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectHoldInput& in) const;
    double rateReserveForPeril(const AmerProjectHoldInput& in) const;
    double rateSurchargeByAge(const AmerProjectHoldInput& in) const;
    double rateExcessForPeril(const AmerProjectHoldInput& in) const;
    double rateReserveByClass(const AmerProjectHoldInput& in) const;
    double rateCommissionForTerm(const AmerProjectHoldInput& in) const;
    double rateSurchargeForTerm(const AmerProjectHoldInput& in) const;
    std::vector<std::string> validate(const AmerProjectHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
