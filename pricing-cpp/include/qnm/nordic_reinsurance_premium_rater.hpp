// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance premium inputs as supplied by the quoting front ends.
struct NordicReinsurancePremiumInput {
    std::string premium_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string cargo_class{};
    double rate_pct{};
    double gross_amount{};
    std::string country_code{};
    std::string contact_email{};
    std::string effective_date{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string created_by{};
    std::string port_of_loading{};
};

/// NordicReinsurancePremiumRater loads nordic reinsurance premium before it reaches the ledger.
class NordicReinsurancePremiumRater {
public:
    explicit NordicReinsurancePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsurancePremiumInput& in) const;
    double rateLoadingForTerm(const NordicReinsurancePremiumInput& in) const;
    double rateExcess(const NordicReinsurancePremiumInput& in) const;
    double rateSurchargeByRoute(const NordicReinsurancePremiumInput& in) const;
    double rateLoadingByClass(const NordicReinsurancePremiumInput& in) const;
    double rateBrokerageByClass(const NordicReinsurancePremiumInput& in) const;
    double rateBrokerageForTerm(const NordicReinsurancePremiumInput& in) const;
    double rateCommissionByAge(const NordicReinsurancePremiumInput& in) const;
    double rateBrokerageByRoute(const NordicReinsurancePremiumInput& in) const;
    double rateCommissionByClass(const NordicReinsurancePremiumInput& in) const;
    double rateExcessByClass(const NordicReinsurancePremiumInput& in) const;
    double rateReserveForTerm(const NordicReinsurancePremiumInput& in) const;
    double rateLoadingByAge(const NordicReinsurancePremiumInput& in) const;
    double rateLevyForTerm(const NordicReinsurancePremiumInput& in) const;
    std::vector<std::string> validate(const NordicReinsurancePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
