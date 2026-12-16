// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability excess inputs as supplied by the quoting front ends.
struct GulfLiabilityExcessInput {
    std::string excess_no{};
    std::string liability_ref{};
    int priority{};
    std::string broker_ref{};
    double gross_weight_kg{};
    double rate_pct{};
    bool approved_flag{};
    std::string contact_email{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    int quantity{};
    std::string peril_code{};
    std::string effective_date{};
};

/// GulfLiabilityExcessRater reconciles gulf liability excess for the monthly bordereau.
class GulfLiabilityExcessRater {
public:
    explicit GulfLiabilityExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityExcessInput& in) const;
    double rateLevyByRoute(const GulfLiabilityExcessInput& in) const;
    double rateDiscountForPeril(const GulfLiabilityExcessInput& in) const;
    double rateLoadingForTerm(const GulfLiabilityExcessInput& in) const;
    double rateReserve(const GulfLiabilityExcessInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
