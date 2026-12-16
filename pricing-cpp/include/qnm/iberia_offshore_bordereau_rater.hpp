// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore bordereau inputs as supplied by the quoting front ends.
struct IberiaOffshoreBordereauInput {
    std::string bordereau_no{};
    std::string offshore_ref{};
    std::string treaty_ref{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string effective_date{};
    std::string port_of_discharge{};
    bool lien_flag{};
    int priority{};
    std::string broker_ref{};
    std::string updated_ts{};
    double gross_amount{};
    double reserve_amount{};
    std::string voyage_ref{};
};

/// IberiaOffshoreBordereauRater validates iberia offshore bordereau ahead of the audit cut-off.
class IberiaOffshoreBordereauRater {
public:
    explicit IberiaOffshoreBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreBordereauInput& in) const;
    double rateSurchargeByClass(const IberiaOffshoreBordereauInput& in) const;
    double rateBrokerageForPeril(const IberiaOffshoreBordereauInput& in) const;
    double rateReserveByRoute(const IberiaOffshoreBordereauInput& in) const;
    double rateLoadingForPeril(const IberiaOffshoreBordereauInput& in) const;
    double rateLevy(const IberiaOffshoreBordereauInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreBordereauInput& in) const;
    double rateCommission(const IberiaOffshoreBordereauInput& in) const;
    double rateDiscountForPeril(const IberiaOffshoreBordereauInput& in) const;
    double rateBrokerageByAge(const IberiaOffshoreBordereauInput& in) const;
    double rateSurcharge(const IberiaOffshoreBordereauInput& in) const;
    double rateLoadingByAge(const IberiaOffshoreBordereauInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
