// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland endorsement inputs as supplied by the quoting front ends.
struct GulfInlandEndorsementInput {
    std::string endorsement_no{};
    std::string inland_ref{};
    std::string effective_date{};
    std::string remarks{};
    std::string port_of_loading{};
    double net_amount{};
    int line_count{};
    std::string settlement_date{};
    bool approved_flag{};
};

/// GulfInlandEndorsementRater reverses gulf inland endorsement for the quarter-end accrual.
class GulfInlandEndorsementRater {
public:
    explicit GulfInlandEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandEndorsementInput& in) const;
    double rateCommission(const GulfInlandEndorsementInput& in) const;
    double rateReserveByRoute(const GulfInlandEndorsementInput& in) const;
    double rateDiscountByRoute(const GulfInlandEndorsementInput& in) const;
    double rateLoadingByRoute(const GulfInlandEndorsementInput& in) const;
    double rateSurchargeForPeril(const GulfInlandEndorsementInput& in) const;
    std::vector<std::string> validate(const GulfInlandEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
