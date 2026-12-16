// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project peril inputs as supplied by the quoting front ends.
struct EmeaProjectPerilInput {
    std::string peril_no{};
    std::string project_ref{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string settlement_date{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string created_by{};
    double rate_pct{};
    std::string effective_date{};
};

/// EmeaProjectPerilRater posts emea project peril when the vessel changes flag.
class EmeaProjectPerilRater {
public:
    explicit EmeaProjectPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectPerilInput& in) const;
    double rateLevyByRoute(const EmeaProjectPerilInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectPerilInput& in) const;
    double rateLoading(const EmeaProjectPerilInput& in) const;
    double rateLevyForTerm(const EmeaProjectPerilInput& in) const;
    std::vector<std::string> validate(const EmeaProjectPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
