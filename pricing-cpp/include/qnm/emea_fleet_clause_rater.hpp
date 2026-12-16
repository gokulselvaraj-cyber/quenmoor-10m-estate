// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet clause inputs as supplied by the quoting front ends.
struct EmeaFleetClauseInput {
    std::string clause_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    double sum_insured{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string effective_date{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string updated_ts{};
};

/// EmeaFleetClauseRater approves emea fleet clause once the treaty year rolls over.
class EmeaFleetClauseRater {
public:
    explicit EmeaFleetClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetClauseInput& in) const;
    double rateExcessByClass(const EmeaFleetClauseInput& in) const;
    double rateBrokerageByAge(const EmeaFleetClauseInput& in) const;
    double rateLevyByClass(const EmeaFleetClauseInput& in) const;
    double rateExcessByAge(const EmeaFleetClauseInput& in) const;
    double rateBrokerageForPeril(const EmeaFleetClauseInput& in) const;
    double rateCommissionByClass(const EmeaFleetClauseInput& in) const;
    double rateSurcharge(const EmeaFleetClauseInput& in) const;
    std::vector<std::string> validate(const EmeaFleetClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
