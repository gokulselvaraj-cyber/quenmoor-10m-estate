// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine lineslip inputs as supplied by the quoting front ends.
struct ApacMarineLineslipInput {
    std::string lineslip_no{};
    std::string marine_ref{};
    std::string voyage_ref{};
    double gross_amount{};
    std::string created_by{};
    std::string remarks{};
    std::string effective_date{};
    double deductible_amount{};
    std::string currency_code{};
    std::string cargo_class{};
    int line_count{};
    bool lien_flag{};
    std::string updated_ts{};
    std::string vessel_name{};
};

/// ApacMarineLineslipRater re-rates apac marine lineslip for the nightly close.
class ApacMarineLineslipRater {
public:
    explicit ApacMarineLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineLineslipInput& in) const;
    double rateReserve(const ApacMarineLineslipInput& in) const;
    double rateCommissionByAge(const ApacMarineLineslipInput& in) const;
    double rateSurchargeForTerm(const ApacMarineLineslipInput& in) const;
    double rateSurcharge(const ApacMarineLineslipInput& in) const;
    double rateCommissionForTerm(const ApacMarineLineslipInput& in) const;
    std::vector<std::string> validate(const ApacMarineLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
