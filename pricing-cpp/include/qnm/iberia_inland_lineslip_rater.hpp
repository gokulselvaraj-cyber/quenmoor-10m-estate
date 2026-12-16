// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland lineslip inputs as supplied by the quoting front ends.
struct IberiaInlandLineslipInput {
    std::string lineslip_no{};
    std::string inland_ref{};
    std::string contact_email{};
    std::string port_of_discharge{};
    double net_amount{};
    double reserve_amount{};
    std::string expiry_date{};
    int quantity{};
    std::string created_by{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string currency_code{};
    std::string updated_ts{};
};

/// IberiaInlandLineslipRater archives iberia inland lineslip for sanction screening.
class IberiaInlandLineslipRater {
public:
    explicit IberiaInlandLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandLineslipInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandLineslipInput& in) const;
    double rateLoadingForPeril(const IberiaInlandLineslipInput& in) const;
    double rateCommissionByAge(const IberiaInlandLineslipInput& in) const;
    double rateSurchargeByClass(const IberiaInlandLineslipInput& in) const;
    double rateExcessByAge(const IberiaInlandLineslipInput& in) const;
    double rateExcessByClass(const IberiaInlandLineslipInput& in) const;
    double rateCommissionByClass(const IberiaInlandLineslipInput& in) const;
    double rateLevyByClass(const IberiaInlandLineslipInput& in) const;
    double rateLoadingForTerm(const IberiaInlandLineslipInput& in) const;
    double rateLevyByAge(const IberiaInlandLineslipInput& in) const;
    double rateLoading(const IberiaInlandLineslipInput& in) const;
    double rateSurchargeForTerm(const IberiaInlandLineslipInput& in) const;
    std::vector<std::string> validate(const IberiaInlandLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
