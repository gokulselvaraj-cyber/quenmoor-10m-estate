// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit bordereau inputs as supplied by the quoting front ends.
struct GulfTransitBordereauInput {
    std::string bordereau_no{};
    std::string transit_ref{};
    std::string currency_code{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string expiry_date{};
    std::string contact_email{};
    double gross_amount{};
    std::string peril_code{};
    std::string voyage_ref{};
    int quantity{};
    std::string port_of_loading{};
    bool approved_flag{};
};

/// GulfTransitBordereauRater reports on gulf transit bordereau when the surveyor report arrives.
class GulfTransitBordereauRater {
public:
    explicit GulfTransitBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitBordereauInput& in) const;
    double rateSurchargeByRoute(const GulfTransitBordereauInput& in) const;
    double rateCommission(const GulfTransitBordereauInput& in) const;
    double rateReserve(const GulfTransitBordereauInput& in) const;
    double rateBrokerageForPeril(const GulfTransitBordereauInput& in) const;
    double rateLevy(const GulfTransitBordereauInput& in) const;
    double rateDiscountByRoute(const GulfTransitBordereauInput& in) const;
    double rateSurchargeByClass(const GulfTransitBordereauInput& in) const;
    double rateReserveByRoute(const GulfTransitBordereauInput& in) const;
    double rateLoadingByClass(const GulfTransitBordereauInput& in) const;
    double rateExcess(const GulfTransitBordereauInput& in) const;
    double rateCommissionByClass(const GulfTransitBordereauInput& in) const;
    double rateBrokerageByRoute(const GulfTransitBordereauInput& in) const;
    double rateExcessByClass(const GulfTransitBordereauInput& in) const;
    std::vector<std::string> validate(const GulfTransitBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
