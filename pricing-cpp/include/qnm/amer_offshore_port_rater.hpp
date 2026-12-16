// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore port inputs as supplied by the quoting front ends.
struct AmerOffshorePortInput {
    std::string port_no{};
    std::string offshore_ref{};
    bool lien_flag{};
    bool cancelled_flag{};
    int priority{};
    std::string expiry_date{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string contact_email{};
};

/// AmerOffshorePortRater enriches amer offshore port before it reaches the ledger.
class AmerOffshorePortRater {
public:
    explicit AmerOffshorePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshorePortInput& in) const;
    double rateBrokerageByClass(const AmerOffshorePortInput& in) const;
    double rateLevyForPeril(const AmerOffshorePortInput& in) const;
    double rateLevyByRoute(const AmerOffshorePortInput& in) const;
    double rateBrokerage(const AmerOffshorePortInput& in) const;
    double rateSurchargeForTerm(const AmerOffshorePortInput& in) const;
    double rateReserveByAge(const AmerOffshorePortInput& in) const;
    double rateDiscountByClass(const AmerOffshorePortInput& in) const;
    double rateDiscountByAge(const AmerOffshorePortInput& in) const;
    double rateCommission(const AmerOffshorePortInput& in) const;
    std::vector<std::string> validate(const AmerOffshorePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
