// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance renewal inputs as supplied by the quoting front ends.
struct NordicReinsuranceRenewalInput {
    std::string renewal_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string contact_email{};
    double rate_pct{};
    std::string settlement_date{};
    int quantity{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    double gross_amount{};
};

/// NordicReinsuranceRenewalRater flags nordic reinsurance renewal before it reaches the ledger.
class NordicReinsuranceRenewalRater {
public:
    explicit NordicReinsuranceRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceRenewalInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceRenewalInput& in) const;
    double rateBrokerageByRoute(const NordicReinsuranceRenewalInput& in) const;
    double rateCommissionByClass(const NordicReinsuranceRenewalInput& in) const;
    double rateDiscountByClass(const NordicReinsuranceRenewalInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceRenewalInput& in) const;
    double rateCommissionByAge(const NordicReinsuranceRenewalInput& in) const;
    double rateLevyForPeril(const NordicReinsuranceRenewalInput& in) const;
    double rateLoadingByClass(const NordicReinsuranceRenewalInput& in) const;
    double rateReserve(const NordicReinsuranceRenewalInput& in) const;
    double rateBrokerageForPeril(const NordicReinsuranceRenewalInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
