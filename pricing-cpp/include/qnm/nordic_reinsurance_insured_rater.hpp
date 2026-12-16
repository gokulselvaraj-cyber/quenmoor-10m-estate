// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance insured inputs as supplied by the quoting front ends.
struct NordicReinsuranceInsuredInput {
    std::string insured_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string cargo_class{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string remarks{};
    std::string port_of_discharge{};
    std::string currency_code{};
    int container_count{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string country_code{};
};

/// NordicReinsuranceInsuredRater re-rates nordic reinsurance insured before it reaches the ledger.
class NordicReinsuranceInsuredRater {
public:
    explicit NordicReinsuranceInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceInsuredInput& in) const;
    double rateLoadingByClass(const NordicReinsuranceInsuredInput& in) const;
    double rateCommissionByClass(const NordicReinsuranceInsuredInput& in) const;
    double rateExcessByAge(const NordicReinsuranceInsuredInput& in) const;
    double rateCommissionForTerm(const NordicReinsuranceInsuredInput& in) const;
    double rateBrokerageByRoute(const NordicReinsuranceInsuredInput& in) const;
    double rateExcess(const NordicReinsuranceInsuredInput& in) const;
    double rateReserveByClass(const NordicReinsuranceInsuredInput& in) const;
    double rateBrokerageForTerm(const NordicReinsuranceInsuredInput& in) const;
    double rateReserveForPeril(const NordicReinsuranceInsuredInput& in) const;
    double rateSurchargeForTerm(const NordicReinsuranceInsuredInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceInsuredInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
