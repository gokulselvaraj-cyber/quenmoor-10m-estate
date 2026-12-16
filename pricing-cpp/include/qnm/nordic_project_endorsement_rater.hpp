// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project endorsement inputs as supplied by the quoting front ends.
struct NordicProjectEndorsementInput {
    std::string endorsement_no{};
    std::string project_ref{};
    std::string effective_date{};
    std::string remarks{};
    int line_count{};
    std::string created_ts{};
    std::string currency_code{};
    std::string voyage_ref{};
    std::string vessel_name{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double net_amount{};
};

/// NordicProjectEndorsementRater allocates nordic project endorsement for the nightly close.
class NordicProjectEndorsementRater {
public:
    explicit NordicProjectEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectEndorsementInput& in) const;
    double rateBrokerageForPeril(const NordicProjectEndorsementInput& in) const;
    double rateReserve(const NordicProjectEndorsementInput& in) const;
    double rateLoadingForTerm(const NordicProjectEndorsementInput& in) const;
    double rateLevyForPeril(const NordicProjectEndorsementInput& in) const;
    double rateLoadingForPeril(const NordicProjectEndorsementInput& in) const;
    double rateExcessForTerm(const NordicProjectEndorsementInput& in) const;
    std::vector<std::string> validate(const NordicProjectEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
