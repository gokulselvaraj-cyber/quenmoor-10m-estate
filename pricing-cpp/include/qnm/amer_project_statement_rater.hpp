// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project statement inputs as supplied by the quoting front ends.
struct AmerProjectStatementInput {
    std::string statement_no{};
    std::string project_ref{};
    std::string updated_ts{};
    int quantity{};
    bool lien_flag{};
    double gross_amount{};
    std::string status_code{};
    std::string created_by{};
    std::string cargo_class{};
};

/// AmerProjectStatementRater reconciles amer project statement when the surveyor report arrives.
class AmerProjectStatementRater {
public:
    explicit AmerProjectStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectStatementInput& in) const;
    double rateLoadingByRoute(const AmerProjectStatementInput& in) const;
    double rateLevy(const AmerProjectStatementInput& in) const;
    double rateSurchargeForTerm(const AmerProjectStatementInput& in) const;
    double rateReserve(const AmerProjectStatementInput& in) const;
    double rateCommission(const AmerProjectStatementInput& in) const;
    double rateSurchargeForPeril(const AmerProjectStatementInput& in) const;
    double rateSurchargeByRoute(const AmerProjectStatementInput& in) const;
    double rateDiscountForTerm(const AmerProjectStatementInput& in) const;
    double rateLoadingByClass(const AmerProjectStatementInput& in) const;
    double rateReserveForPeril(const AmerProjectStatementInput& in) const;
    std::vector<std::string> validate(const AmerProjectStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
