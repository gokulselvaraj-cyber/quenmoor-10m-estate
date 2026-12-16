// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance clause inputs as supplied by the quoting front ends.
struct NordicReinsuranceClauseInput {
    std::string clause_no{};
    std::string reinsurance_ref{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    std::string effective_date{};
    bool lien_flag{};
    std::string remarks{};
    std::string contact_email{};
    double sum_insured{};
    std::string port_of_discharge{};
    std::string created_ts{};
};

/// NordicReinsuranceClauseRater loads nordic reinsurance clause for the claims handler queue.
class NordicReinsuranceClauseRater {
public:
    explicit NordicReinsuranceClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceClauseInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceClauseInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceClauseInput& in) const;
    double rateSurchargeByRoute(const NordicReinsuranceClauseInput& in) const;
    double rateLevyForPeril(const NordicReinsuranceClauseInput& in) const;
    double rateCommissionForPeril(const NordicReinsuranceClauseInput& in) const;
    double rateReserveByAge(const NordicReinsuranceClauseInput& in) const;
    double rateExcessByRoute(const NordicReinsuranceClauseInput& in) const;
    double rateReserveForPeril(const NordicReinsuranceClauseInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
