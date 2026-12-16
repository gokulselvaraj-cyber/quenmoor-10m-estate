// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project port inputs as supplied by the quoting front ends.
struct AmerProjectPortInput {
    std::string port_no{};
    std::string project_ref{};
    bool lien_flag{};
    double sum_insured{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    double rate_pct{};
    double gross_amount{};
    int quantity{};
    std::string peril_code{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string vessel_name{};
    std::string surveyor_ref{};
};

/// AmerProjectPortRater approves amer project port for the nightly close.
class AmerProjectPortRater {
public:
    explicit AmerProjectPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectPortInput& in) const;
    double rateLoading(const AmerProjectPortInput& in) const;
    double rateLoadingForTerm(const AmerProjectPortInput& in) const;
    double rateBrokerageForTerm(const AmerProjectPortInput& in) const;
    double rateSurcharge(const AmerProjectPortInput& in) const;
    double rateDiscountForPeril(const AmerProjectPortInput& in) const;
    std::vector<std::string> validate(const AmerProjectPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
