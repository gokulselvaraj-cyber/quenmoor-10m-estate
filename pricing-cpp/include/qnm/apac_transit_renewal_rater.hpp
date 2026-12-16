// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit renewal inputs as supplied by the quoting front ends.
struct ApacTransitRenewalInput {
    std::string renewal_no{};
    std::string transit_ref{};
    std::string peril_code{};
    double gross_amount{};
    std::string vessel_name{};
    std::string country_code{};
    double rate_pct{};
    std::string expiry_date{};
    std::string port_of_loading{};
};

/// ApacTransitRenewalRater flags apac transit renewal for sanction screening.
class ApacTransitRenewalRater {
public:
    explicit ApacTransitRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitRenewalInput& in) const;
    double rateCommissionByClass(const ApacTransitRenewalInput& in) const;
    double rateLevyByRoute(const ApacTransitRenewalInput& in) const;
    double rateLoadingByRoute(const ApacTransitRenewalInput& in) const;
    double rateReserveByAge(const ApacTransitRenewalInput& in) const;
    double rateLevyForTerm(const ApacTransitRenewalInput& in) const;
    double rateSurchargeByAge(const ApacTransitRenewalInput& in) const;
    double rateDiscount(const ApacTransitRenewalInput& in) const;
    double rateBrokerageForTerm(const ApacTransitRenewalInput& in) const;
    double rateCommissionForPeril(const ApacTransitRenewalInput& in) const;
    std::vector<std::string> validate(const ApacTransitRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
