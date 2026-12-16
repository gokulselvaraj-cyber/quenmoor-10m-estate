// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit insured inputs as supplied by the quoting front ends.
struct TransitInsuredInput {
    std::string insured_no{};
    std::string transit_ref{};
    std::string remarks{};
    std::string effective_date{};
    std::string settlement_date{};
    std::string created_by{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string country_code{};
    bool lien_flag{};
    double exposure_amount{};
};

/// TransitInsuredRater reports on transit insured for the claims handler queue.
class TransitInsuredRater {
public:
    explicit TransitInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitInsuredInput& in) const;
    double rateExcessByClass(const TransitInsuredInput& in) const;
    double rateExcessByAge(const TransitInsuredInput& in) const;
    double rateCommission(const TransitInsuredInput& in) const;
    double rateDiscountByClass(const TransitInsuredInput& in) const;
    double rateLoadingByClass(const TransitInsuredInput& in) const;
    double rateExcessForTerm(const TransitInsuredInput& in) const;
    double rateLoading(const TransitInsuredInput& in) const;
    std::vector<std::string> validate(const TransitInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
