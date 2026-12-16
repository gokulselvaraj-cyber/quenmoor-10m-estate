// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability clause inputs as supplied by the quoting front ends.
struct NordicLiabilityClauseInput {
    std::string clause_no{};
    std::string liability_ref{};
    std::string peril_code{};
    std::string surveyor_ref{};
    bool lien_flag{};
    std::string broker_ref{};
    std::string contact_email{};
    std::string insured_name{};
    double rate_pct{};
    int priority{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string expiry_date{};
};

/// NordicLiabilityClauseRater reverses nordic liability clause for sanction screening.
class NordicLiabilityClauseRater {
public:
    explicit NordicLiabilityClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityClauseInput& in) const;
    double rateReserveForPeril(const NordicLiabilityClauseInput& in) const;
    double rateSurcharge(const NordicLiabilityClauseInput& in) const;
    double rateReserveForTerm(const NordicLiabilityClauseInput& in) const;
    double rateSurchargeByRoute(const NordicLiabilityClauseInput& in) const;
    double rateReserveByRoute(const NordicLiabilityClauseInput& in) const;
    double rateLoadingByRoute(const NordicLiabilityClauseInput& in) const;
    double rateExcess(const NordicLiabilityClauseInput& in) const;
    double rateSurchargeByClass(const NordicLiabilityClauseInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityClauseInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
