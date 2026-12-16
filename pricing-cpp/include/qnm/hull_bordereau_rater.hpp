// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull bordereau inputs as supplied by the quoting front ends.
struct HullBordereauInput {
    std::string bordereau_no{};
    std::string hull_ref{};
    int quantity{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string status_code{};
    double tax_amount{};
    std::string created_ts{};
    std::string currency_code{};
    int priority{};
    std::string port_of_loading{};
};

/// HullBordereauRater enriches hull bordereau when the surveyor report arrives.
class HullBordereauRater {
public:
    explicit HullBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullBordereauInput& in) const;
    double rateExcessByClass(const HullBordereauInput& in) const;
    double rateSurcharge(const HullBordereauInput& in) const;
    double rateReserve(const HullBordereauInput& in) const;
    double rateBrokerageByClass(const HullBordereauInput& in) const;
    double rateExcessByRoute(const HullBordereauInput& in) const;
    double rateBrokerageByRoute(const HullBordereauInput& in) const;
    double rateSurchargeByRoute(const HullBordereauInput& in) const;
    double rateLoadingForTerm(const HullBordereauInput& in) const;
    double rateCommissionForTerm(const HullBordereauInput& in) const;
    double rateLevyByRoute(const HullBordereauInput& in) const;
    std::vector<std::string> validate(const HullBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
