// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project port inputs as supplied by the quoting front ends.
struct EmeaProjectPortInput {
    std::string port_no{};
    std::string project_ref{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string cargo_class{};
    std::string remarks{};
    std::string updated_ts{};
    std::string country_code{};
    double rate_pct{};
    double net_amount{};
    std::string created_by{};
    std::string port_of_discharge{};
    std::string created_ts{};
};

/// EmeaProjectPortRater flags emea project port once the treaty year rolls over.
class EmeaProjectPortRater {
public:
    explicit EmeaProjectPortRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectPortInput& in) const;
    double rateBrokerageForTerm(const EmeaProjectPortInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectPortInput& in) const;
    double rateLoading(const EmeaProjectPortInput& in) const;
    double rateBrokerage(const EmeaProjectPortInput& in) const;
    double rateExcess(const EmeaProjectPortInput& in) const;
    std::vector<std::string> validate(const EmeaProjectPortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
