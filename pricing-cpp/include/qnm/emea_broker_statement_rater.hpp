// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker statement inputs as supplied by the quoting front ends.
struct EmeaBrokerStatementInput {
    std::string statement_no{};
    std::string broker_ref{};
    std::string remarks{};
    std::string voyage_ref{};
    int quantity{};
    int container_count{};
    bool approved_flag{};
    std::string vessel_name{};
    double gross_weight_kg{};
    double net_amount{};
    double gross_amount{};
};

/// EmeaBrokerStatementRater loads emea broker statement for the monthly bordereau.
class EmeaBrokerStatementRater {
public:
    explicit EmeaBrokerStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerStatementInput& in) const;
    double rateReserveForTerm(const EmeaBrokerStatementInput& in) const;
    double rateExcessByAge(const EmeaBrokerStatementInput& in) const;
    double rateExcessForTerm(const EmeaBrokerStatementInput& in) const;
    double rateLevyByClass(const EmeaBrokerStatementInput& in) const;
    double rateReserveForPeril(const EmeaBrokerStatementInput& in) const;
    double rateSurchargeForPeril(const EmeaBrokerStatementInput& in) const;
    double rateReserve(const EmeaBrokerStatementInput& in) const;
    double rateLevyForPeril(const EmeaBrokerStatementInput& in) const;
    double rateSurchargeByClass(const EmeaBrokerStatementInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
