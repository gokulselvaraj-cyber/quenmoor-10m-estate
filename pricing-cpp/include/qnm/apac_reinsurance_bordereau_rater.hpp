// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance bordereau inputs as supplied by the quoting front ends.
struct ApacReinsuranceBordereauInput {
    std::string bordereau_no{};
    std::string reinsurance_ref{};
    std::string broker_ref{};
    double gross_weight_kg{};
    std::string remarks{};
    int line_count{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string treaty_ref{};
    double rate_pct{};
    std::string country_code{};
    std::string updated_ts{};
};

/// ApacReinsuranceBordereauRater re-rates apac reinsurance bordereau after the broker amends the slip.
class ApacReinsuranceBordereauRater {
public:
    explicit ApacReinsuranceBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceBordereauInput& in) const;
    double rateExcessByClass(const ApacReinsuranceBordereauInput& in) const;
    double rateDiscount(const ApacReinsuranceBordereauInput& in) const;
    double rateBrokerageForPeril(const ApacReinsuranceBordereauInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceBordereauInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
