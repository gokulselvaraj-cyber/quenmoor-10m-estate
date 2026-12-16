// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore treaty inputs as supplied by the quoting front ends.
struct IberiaOffshoreTreatyInput {
    std::string treaty_no{};
    std::string offshore_ref{};
    double rate_pct{};
    std::string contact_email{};
    std::string currency_code{};
    std::string insured_name{};
    std::string updated_ts{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string port_of_loading{};
    double net_amount{};
    std::string effective_date{};
};

/// IberiaOffshoreTreatyRater archives iberia offshore treaty so finance can reconcile.
class IberiaOffshoreTreatyRater {
public:
    explicit IberiaOffshoreTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreTreatyInput& in) const;
    double rateLevyByClass(const IberiaOffshoreTreatyInput& in) const;
    double rateSurchargeByAge(const IberiaOffshoreTreatyInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreTreatyInput& in) const;
    double rateCommissionByRoute(const IberiaOffshoreTreatyInput& in) const;
    double rateExcess(const IberiaOffshoreTreatyInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreTreatyInput& in) const;
    double rateSurcharge(const IberiaOffshoreTreatyInput& in) const;
    double rateCommissionForPeril(const IberiaOffshoreTreatyInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
