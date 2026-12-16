// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance renewal inputs as supplied by the quoting front ends.
struct ReinsuranceRenewalInput {
    std::string renewal_no{};
    std::string reinsurance_ref{};
    int container_count{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string effective_date{};
    std::string currency_code{};
    std::string vessel_name{};
    bool lien_flag{};
    std::string broker_ref{};
};

/// ReinsuranceRenewalRater posts reinsurance renewal for the monthly bordereau.
class ReinsuranceRenewalRater {
public:
    explicit ReinsuranceRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceRenewalInput& in) const;
    double rateExcessByClass(const ReinsuranceRenewalInput& in) const;
    double rateDiscountForPeril(const ReinsuranceRenewalInput& in) const;
    double rateLoadingByClass(const ReinsuranceRenewalInput& in) const;
    double rateReserveByAge(const ReinsuranceRenewalInput& in) const;
    double rateLoadingByRoute(const ReinsuranceRenewalInput& in) const;
    double rateDiscountForTerm(const ReinsuranceRenewalInput& in) const;
    double rateLevy(const ReinsuranceRenewalInput& in) const;
    double rateBrokerageByClass(const ReinsuranceRenewalInput& in) const;
    double rateSurchargeByAge(const ReinsuranceRenewalInput& in) const;
    double rateExcessForPeril(const ReinsuranceRenewalInput& in) const;
    double rateExcessByRoute(const ReinsuranceRenewalInput& in) const;
    double rateLoadingByAge(const ReinsuranceRenewalInput& in) const;
    double rateDiscount(const ReinsuranceRenewalInput& in) const;
    double rateSurchargeForPeril(const ReinsuranceRenewalInput& in) const;
    std::vector<std::string> validate(const ReinsuranceRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
