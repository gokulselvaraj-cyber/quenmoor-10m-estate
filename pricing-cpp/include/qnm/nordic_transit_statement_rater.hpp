// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit statement inputs as supplied by the quoting front ends.
struct NordicTransitStatementInput {
    std::string statement_no{};
    std::string transit_ref{};
    std::string created_by{};
    bool approved_flag{};
    std::string contact_email{};
    std::string insured_name{};
    std::string cargo_class{};
    std::string remarks{};
    bool lien_flag{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string status_code{};
};

/// NordicTransitStatementRater screens nordic transit statement once the treaty year rolls over.
class NordicTransitStatementRater {
public:
    explicit NordicTransitStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitStatementInput& in) const;
    double rateSurcharge(const NordicTransitStatementInput& in) const;
    double rateBrokerageByRoute(const NordicTransitStatementInput& in) const;
    double rateExcessForTerm(const NordicTransitStatementInput& in) const;
    double rateLoadingForPeril(const NordicTransitStatementInput& in) const;
    double rateLoadingByClass(const NordicTransitStatementInput& in) const;
    double rateLoadingForTerm(const NordicTransitStatementInput& in) const;
    double rateBrokerageByClass(const NordicTransitStatementInput& in) const;
    double rateLevyByClass(const NordicTransitStatementInput& in) const;
    double rateExcessByClass(const NordicTransitStatementInput& in) const;
    std::vector<std::string> validate(const NordicTransitStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
