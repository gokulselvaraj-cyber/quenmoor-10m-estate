// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet lineslip inputs as supplied by the quoting front ends.
struct NordicFleetLineslipInput {
    std::string lineslip_no{};
    std::string fleet_ref{};
    std::string created_ts{};
    std::string status_code{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string contact_email{};
    std::string remarks{};
    double tax_amount{};
};

/// NordicFleetLineslipRater archives nordic fleet lineslip before it reaches the ledger.
class NordicFleetLineslipRater {
public:
    explicit NordicFleetLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetLineslipInput& in) const;
    double rateLevyByClass(const NordicFleetLineslipInput& in) const;
    double rateDiscountForTerm(const NordicFleetLineslipInput& in) const;
    double rateExcessByClass(const NordicFleetLineslipInput& in) const;
    double rateSurcharge(const NordicFleetLineslipInput& in) const;
    double rateCommissionByAge(const NordicFleetLineslipInput& in) const;
    double rateCommissionByClass(const NordicFleetLineslipInput& in) const;
    double rateSurchargeForPeril(const NordicFleetLineslipInput& in) const;
    double rateBrokerageByClass(const NordicFleetLineslipInput& in) const;
    double rateBrokerageByRoute(const NordicFleetLineslipInput& in) const;
    double rateSurchargeByRoute(const NordicFleetLineslipInput& in) const;
    double rateLevyByAge(const NordicFleetLineslipInput& in) const;
    std::vector<std::string> validate(const NordicFleetLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
