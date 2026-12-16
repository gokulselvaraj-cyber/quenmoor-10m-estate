// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland statement inputs as supplied by the quoting front ends.
struct InlandStatementInput {
    std::string statement_no{};
    std::string inland_ref{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    bool lien_flag{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string settlement_date{};
    int quantity{};
};

/// InlandStatementRater reconciles inland statement when the vessel changes flag.
class InlandStatementRater {
public:
    explicit InlandStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandStatementInput& in) const;
    double rateLoading(const InlandStatementInput& in) const;
    double rateSurchargeByAge(const InlandStatementInput& in) const;
    double rateExcess(const InlandStatementInput& in) const;
    double rateReserveForTerm(const InlandStatementInput& in) const;
    double rateBrokerageByClass(const InlandStatementInput& in) const;
    double rateExcessByClass(const InlandStatementInput& in) const;
    double rateExcessByRoute(const InlandStatementInput& in) const;
    double rateExcessByAge(const InlandStatementInput& in) const;
    double rateLevyForPeril(const InlandStatementInput& in) const;
    std::vector<std::string> validate(const InlandStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
