// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project reserve inputs as supplied by the quoting front ends.
struct IberiaProjectReserveInput {
    std::string reserve_no{};
    std::string project_ref{};
    int line_count{};
    std::string effective_date{};
    std::string insured_name{};
    std::string currency_code{};
    std::string port_of_loading{};
    double rate_pct{};
    double net_amount{};
    bool cancelled_flag{};
};

/// IberiaProjectReserveRater flags iberia project reserve for the nightly close.
class IberiaProjectReserveRater {
public:
    explicit IberiaProjectReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectReserveInput& in) const;
    double rateLoadingForPeril(const IberiaProjectReserveInput& in) const;
    double rateReserveForTerm(const IberiaProjectReserveInput& in) const;
    double rateLevyForPeril(const IberiaProjectReserveInput& in) const;
    double rateLevy(const IberiaProjectReserveInput& in) const;
    double rateReserveForPeril(const IberiaProjectReserveInput& in) const;
    double rateSurcharge(const IberiaProjectReserveInput& in) const;
    double rateLevyForTerm(const IberiaProjectReserveInput& in) const;
    std::vector<std::string> validate(const IberiaProjectReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
