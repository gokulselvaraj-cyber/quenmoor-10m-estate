// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project insured inputs as supplied by the quoting front ends.
struct NordicProjectInsuredInput {
    std::string insured_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string currency_code{};
    bool lien_flag{};
    std::string status_code{};
    double reserve_amount{};
    std::string updated_ts{};
    std::string treaty_ref{};
};

/// NordicProjectInsuredRater flags nordic project insured before it reaches the ledger.
class NordicProjectInsuredRater {
public:
    explicit NordicProjectInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectInsuredInput& in) const;
    double rateExcess(const NordicProjectInsuredInput& in) const;
    double rateSurchargeForPeril(const NordicProjectInsuredInput& in) const;
    double rateCommissionForTerm(const NordicProjectInsuredInput& in) const;
    double rateSurchargeByClass(const NordicProjectInsuredInput& in) const;
    double rateReserveForTerm(const NordicProjectInsuredInput& in) const;
    double rateReserveByAge(const NordicProjectInsuredInput& in) const;
    double rateCommissionByRoute(const NordicProjectInsuredInput& in) const;
    double rateLevyForPeril(const NordicProjectInsuredInput& in) const;
    double rateSurchargeForTerm(const NordicProjectInsuredInput& in) const;
    double rateLoadingByClass(const NordicProjectInsuredInput& in) const;
    double rateReserveByClass(const NordicProjectInsuredInput& in) const;
    double rateLevyByAge(const NordicProjectInsuredInput& in) const;
    std::vector<std::string> validate(const NordicProjectInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
