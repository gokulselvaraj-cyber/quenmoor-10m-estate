// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability rate inputs as supplied by the quoting front ends.
struct GulfLiabilityRateInput {
    std::string rate_no{};
    std::string liability_ref{};
    double tax_amount{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    std::string surveyor_ref{};
    bool lien_flag{};
    double rate_pct{};
    std::string updated_ts{};
    double gross_amount{};
};

/// GulfLiabilityRateRater extracts gulf liability rate once the treaty year rolls over.
class GulfLiabilityRateRater {
public:
    explicit GulfLiabilityRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityRateInput& in) const;
    double rateSurchargeForTerm(const GulfLiabilityRateInput& in) const;
    double rateBrokerageByRoute(const GulfLiabilityRateInput& in) const;
    double rateLevyByClass(const GulfLiabilityRateInput& in) const;
    double rateExcess(const GulfLiabilityRateInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
