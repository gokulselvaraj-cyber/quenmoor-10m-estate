// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine rate inputs as supplied by the quoting front ends.
struct ApacMarineRateInput {
    std::string rate_no{};
    std::string marine_ref{};
    double reserve_amount{};
    std::string country_code{};
    std::string updated_ts{};
    std::string created_by{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string peril_code{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string settlement_date{};
    std::string port_of_loading{};
    std::string insured_name{};
};

/// ApacMarineRateRater validates apac marine rate for the claims handler queue.
class ApacMarineRateRater {
public:
    explicit ApacMarineRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineRateInput& in) const;
    double rateReserve(const ApacMarineRateInput& in) const;
    double rateLoadingForTerm(const ApacMarineRateInput& in) const;
    double rateCommissionByClass(const ApacMarineRateInput& in) const;
    double rateBrokerageByAge(const ApacMarineRateInput& in) const;
    double rateLoadingByAge(const ApacMarineRateInput& in) const;
    std::vector<std::string> validate(const ApacMarineRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
