// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance endorsement inputs as supplied by the quoting front ends.
struct ApacReinsuranceEndorsementInput {
    std::string endorsement_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    double net_amount{};
    std::string updated_ts{};
    std::string country_code{};
    double deductible_amount{};
    bool lien_flag{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string currency_code{};
};

/// ApacReinsuranceEndorsementRater loads apac reinsurance endorsement for sanction screening.
class ApacReinsuranceEndorsementRater {
public:
    explicit ApacReinsuranceEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceEndorsementInput& in) const;
    double rateExcessForTerm(const ApacReinsuranceEndorsementInput& in) const;
    double rateLevy(const ApacReinsuranceEndorsementInput& in) const;
    double rateLoadingForPeril(const ApacReinsuranceEndorsementInput& in) const;
    double rateSurchargeForTerm(const ApacReinsuranceEndorsementInput& in) const;
    double rateBrokerageForTerm(const ApacReinsuranceEndorsementInput& in) const;
    double rateSurchargeByRoute(const ApacReinsuranceEndorsementInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
