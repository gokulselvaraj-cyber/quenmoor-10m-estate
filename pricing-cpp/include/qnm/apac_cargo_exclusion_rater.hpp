// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo exclusion inputs as supplied by the quoting front ends.
struct ApacCargoExclusionInput {
    std::string exclusion_no{};
    std::string cargo_ref{};
    bool approved_flag{};
    std::string created_by{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string remarks{};
    bool lien_flag{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string updated_ts{};
    std::string created_ts{};
    std::string currency_code{};
    int line_count{};
};

/// ApacCargoExclusionRater screens apac cargo exclusion for sanction screening.
class ApacCargoExclusionRater {
public:
    explicit ApacCargoExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoExclusionInput& in) const;
    double rateDiscountForTerm(const ApacCargoExclusionInput& in) const;
    double rateCommissionByClass(const ApacCargoExclusionInput& in) const;
    double rateExcessForPeril(const ApacCargoExclusionInput& in) const;
    double rateSurcharge(const ApacCargoExclusionInput& in) const;
    double rateReserveByAge(const ApacCargoExclusionInput& in) const;
    double rateDiscountByRoute(const ApacCargoExclusionInput& in) const;
    std::vector<std::string> validate(const ApacCargoExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
