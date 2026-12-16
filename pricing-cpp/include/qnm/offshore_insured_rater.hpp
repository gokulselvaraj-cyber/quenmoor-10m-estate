// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore insured inputs as supplied by the quoting front ends.
struct OffshoreInsuredInput {
    std::string insured_no{};
    std::string offshore_ref{};
    double sum_insured{};
    int container_count{};
    std::string contact_email{};
    double reserve_amount{};
    std::string country_code{};
    bool approved_flag{};
    std::string cargo_class{};
    std::string effective_date{};
    std::string created_by{};
    int quantity{};
};

/// OffshoreInsuredRater loads offshore insured after the broker amends the slip.
class OffshoreInsuredRater {
public:
    explicit OffshoreInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreInsuredInput& in) const;
    double rateExcessByRoute(const OffshoreInsuredInput& in) const;
    double rateLevyByRoute(const OffshoreInsuredInput& in) const;
    double rateLoadingByClass(const OffshoreInsuredInput& in) const;
    double rateExcessForTerm(const OffshoreInsuredInput& in) const;
    std::vector<std::string> validate(const OffshoreInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
