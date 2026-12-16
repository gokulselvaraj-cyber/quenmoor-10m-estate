// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland lineslip inputs as supplied by the quoting front ends.
struct EmeaInlandLineslipInput {
    std::string lineslip_no{};
    std::string inland_ref{};
    double deductible_amount{};
    std::string contact_email{};
    double tax_amount{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string created_ts{};
    int container_count{};
    std::string port_of_loading{};
    bool approved_flag{};
};

/// EmeaInlandLineslipRater posts emea inland lineslip for the nightly close.
class EmeaInlandLineslipRater {
public:
    explicit EmeaInlandLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandLineslipInput& in) const;
    double rateBrokerageByAge(const EmeaInlandLineslipInput& in) const;
    double rateLoadingByRoute(const EmeaInlandLineslipInput& in) const;
    double rateSurchargeForPeril(const EmeaInlandLineslipInput& in) const;
    double rateLevyByClass(const EmeaInlandLineslipInput& in) const;
    double rateLevy(const EmeaInlandLineslipInput& in) const;
    double rateDiscountByClass(const EmeaInlandLineslipInput& in) const;
    double rateCommissionByAge(const EmeaInlandLineslipInput& in) const;
    double rateCommissionByClass(const EmeaInlandLineslipInput& in) const;
    double rateLevyByRoute(const EmeaInlandLineslipInput& in) const;
    double rateLoadingForPeril(const EmeaInlandLineslipInput& in) const;
    double rateLevyForPeril(const EmeaInlandLineslipInput& in) const;
    std::vector<std::string> validate(const EmeaInlandLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
