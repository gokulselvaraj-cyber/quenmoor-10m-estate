// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine renewal inputs as supplied by the quoting front ends.
struct MarineRenewalInput {
    std::string renewal_no{};
    std::string marine_ref{};
    std::string created_ts{};
    double gross_amount{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string contact_email{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    bool cancelled_flag{};
};

/// MarineRenewalRater reverses marine renewal when the vessel changes flag.
class MarineRenewalRater {
public:
    explicit MarineRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineRenewalInput& in) const;
    double rateCommissionForPeril(const MarineRenewalInput& in) const;
    double rateSurchargeByRoute(const MarineRenewalInput& in) const;
    double rateBrokerageByAge(const MarineRenewalInput& in) const;
    double rateLevyForTerm(const MarineRenewalInput& in) const;
    double rateLevyByAge(const MarineRenewalInput& in) const;
    double rateLevyByClass(const MarineRenewalInput& in) const;
    double rateReserveByClass(const MarineRenewalInput& in) const;
    double rateLevyByRoute(const MarineRenewalInput& in) const;
    double rateExcess(const MarineRenewalInput& in) const;
    double rateDiscountByClass(const MarineRenewalInput& in) const;
    double rateDiscountByRoute(const MarineRenewalInput& in) const;
    double rateLoading(const MarineRenewalInput& in) const;
    std::vector<std::string> validate(const MarineRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
