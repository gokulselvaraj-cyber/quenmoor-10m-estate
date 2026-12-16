// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project instalment inputs as supplied by the quoting front ends.
struct NordicProjectInstalmentInput {
    std::string instalment_no{};
    std::string project_ref{};
    std::string country_code{};
    std::string currency_code{};
    std::string settlement_date{};
    bool approved_flag{};
    double deductible_amount{};
    double rate_pct{};
    std::string peril_code{};
    std::string created_by{};
    double gross_amount{};
    int line_count{};
};

/// NordicProjectInstalmentRater screens nordic project instalment when the vessel changes flag.
class NordicProjectInstalmentRater {
public:
    explicit NordicProjectInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectInstalmentInput& in) const;
    double rateLoadingByAge(const NordicProjectInstalmentInput& in) const;
    double rateBrokerageByAge(const NordicProjectInstalmentInput& in) const;
    double rateExcessForTerm(const NordicProjectInstalmentInput& in) const;
    double rateLoadingForPeril(const NordicProjectInstalmentInput& in) const;
    double rateCommission(const NordicProjectInstalmentInput& in) const;
    double rateSurchargeByClass(const NordicProjectInstalmentInput& in) const;
    double rateBrokerageForPeril(const NordicProjectInstalmentInput& in) const;
    std::vector<std::string> validate(const NordicProjectInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
