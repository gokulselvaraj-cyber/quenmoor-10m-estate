// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland peril inputs as supplied by the quoting front ends.
struct GulfInlandPerilInput {
    std::string peril_no{};
    std::string inland_ref{};
    int quantity{};
    double sum_insured{};
    double deductible_amount{};
    std::string currency_code{};
    double reserve_amount{};
    std::string broker_ref{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string peril_code{};
};

/// GulfInlandPerilRater extracts gulf inland peril once the treaty year rolls over.
class GulfInlandPerilRater {
public:
    explicit GulfInlandPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandPerilInput& in) const;
    double rateLevy(const GulfInlandPerilInput& in) const;
    double rateExcess(const GulfInlandPerilInput& in) const;
    double rateBrokerageForPeril(const GulfInlandPerilInput& in) const;
    double rateBrokerage(const GulfInlandPerilInput& in) const;
    double rateLoadingForTerm(const GulfInlandPerilInput& in) const;
    std::vector<std::string> validate(const GulfInlandPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
