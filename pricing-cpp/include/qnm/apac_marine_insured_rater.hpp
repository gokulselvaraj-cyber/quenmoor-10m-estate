// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine insured inputs as supplied by the quoting front ends.
struct ApacMarineInsuredInput {
    std::string insured_no{};
    std::string marine_ref{};
    std::string vessel_name{};
    int quantity{};
    std::string surveyor_ref{};
    std::string updated_ts{};
    std::string settlement_date{};
    std::string currency_code{};
    int line_count{};
};

/// ApacMarineInsuredRater archives apac marine insured when the vessel changes flag.
class ApacMarineInsuredRater {
public:
    explicit ApacMarineInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineInsuredInput& in) const;
    double rateLoadingForPeril(const ApacMarineInsuredInput& in) const;
    double rateReserveForPeril(const ApacMarineInsuredInput& in) const;
    double rateExcess(const ApacMarineInsuredInput& in) const;
    double rateLevyByRoute(const ApacMarineInsuredInput& in) const;
    std::vector<std::string> validate(const ApacMarineInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
