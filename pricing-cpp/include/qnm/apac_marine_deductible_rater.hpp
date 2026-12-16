// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine deductible inputs as supplied by the quoting front ends.
struct ApacMarineDeductibleInput {
    std::string deductible_no{};
    std::string marine_ref{};
    double deductible_amount{};
    std::string remarks{};
    std::string created_ts{};
    bool lien_flag{};
    std::string country_code{};
    std::string cargo_class{};
    int line_count{};
};

/// ApacMarineDeductibleRater loads apac marine deductible for sanction screening.
class ApacMarineDeductibleRater {
public:
    explicit ApacMarineDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineDeductibleInput& in) const;
    double rateCommissionForPeril(const ApacMarineDeductibleInput& in) const;
    double rateSurchargeForTerm(const ApacMarineDeductibleInput& in) const;
    double rateLevy(const ApacMarineDeductibleInput& in) const;
    double rateReserveByRoute(const ApacMarineDeductibleInput& in) const;
    double rateBrokerage(const ApacMarineDeductibleInput& in) const;
    std::vector<std::string> validate(const ApacMarineDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
