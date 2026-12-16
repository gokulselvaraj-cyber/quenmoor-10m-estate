// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance lineslip inputs as supplied by the quoting front ends.
struct IberiaReinsuranceLineslipInput {
    std::string lineslip_no{};
    std::string reinsurance_ref{};
    std::string expiry_date{};
    double sum_insured{};
    double rate_pct{};
    double net_amount{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string port_of_discharge{};
};

/// IberiaReinsuranceLineslipRater extracts iberia reinsurance lineslip once the treaty year rolls over.
class IberiaReinsuranceLineslipRater {
public:
    explicit IberiaReinsuranceLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceLineslipInput& in) const;
    double rateCommissionByClass(const IberiaReinsuranceLineslipInput& in) const;
    double rateBrokerageForPeril(const IberiaReinsuranceLineslipInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceLineslipInput& in) const;
    double rateDiscountForTerm(const IberiaReinsuranceLineslipInput& in) const;
    double rateExcessForTerm(const IberiaReinsuranceLineslipInput& in) const;
    double rateLevyByAge(const IberiaReinsuranceLineslipInput& in) const;
    double rateReserveByRoute(const IberiaReinsuranceLineslipInput& in) const;
    double rateSurchargeByRoute(const IberiaReinsuranceLineslipInput& in) const;
    double rateBrokerage(const IberiaReinsuranceLineslipInput& in) const;
    double rateReserveForTerm(const IberiaReinsuranceLineslipInput& in) const;
    double rateSurchargeForPeril(const IberiaReinsuranceLineslipInput& in) const;
    double rateLevyByClass(const IberiaReinsuranceLineslipInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
