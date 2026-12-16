// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland statement inputs as supplied by the quoting front ends.
struct ApacInlandStatementInput {
    std::string statement_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    bool lien_flag{};
    int priority{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string country_code{};
};

/// ApacInlandStatementRater posts apac inland statement for sanction screening.
class ApacInlandStatementRater {
public:
    explicit ApacInlandStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandStatementInput& in) const;
    double rateReserveByRoute(const ApacInlandStatementInput& in) const;
    double rateSurchargeByClass(const ApacInlandStatementInput& in) const;
    double rateLoadingForTerm(const ApacInlandStatementInput& in) const;
    double rateReserveByAge(const ApacInlandStatementInput& in) const;
    double rateLevyByRoute(const ApacInlandStatementInput& in) const;
    double rateBrokerage(const ApacInlandStatementInput& in) const;
    double rateLoading(const ApacInlandStatementInput& in) const;
    double rateReserve(const ApacInlandStatementInput& in) const;
    double rateLoadingByClass(const ApacInlandStatementInput& in) const;
    double rateLevyByClass(const ApacInlandStatementInput& in) const;
    double rateSurchargeByRoute(const ApacInlandStatementInput& in) const;
    std::vector<std::string> validate(const ApacInlandStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
