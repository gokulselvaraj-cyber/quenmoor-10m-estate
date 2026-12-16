// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project clause inputs as supplied by the quoting front ends.
struct EmeaProjectClauseInput {
    std::string clause_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    int priority{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double deductible_amount{};
    bool approved_flag{};
};

/// EmeaProjectClauseRater extracts emea project clause when the vessel changes flag.
class EmeaProjectClauseRater {
public:
    explicit EmeaProjectClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectClauseInput& in) const;
    double rateDiscountForPeril(const EmeaProjectClauseInput& in) const;
    double rateLoadingForTerm(const EmeaProjectClauseInput& in) const;
    double rateReserve(const EmeaProjectClauseInput& in) const;
    double rateBrokerageForTerm(const EmeaProjectClauseInput& in) const;
    double rateLevyByRoute(const EmeaProjectClauseInput& in) const;
    double rateLevyByClass(const EmeaProjectClauseInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectClauseInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectClauseInput& in) const;
    double rateSurchargeByAge(const EmeaProjectClauseInput& in) const;
    double rateLoadingByClass(const EmeaProjectClauseInput& in) const;
    double rateBrokerage(const EmeaProjectClauseInput& in) const;
    double rateExcessForPeril(const EmeaProjectClauseInput& in) const;
    std::vector<std::string> validate(const EmeaProjectClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
