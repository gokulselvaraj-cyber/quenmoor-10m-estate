// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance endorsement inputs as supplied by the quoting front ends.
struct ReinsuranceEndorsementInput {
    std::string endorsement_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    std::string status_code{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string cargo_class{};
    std::string remarks{};
    std::string surveyor_ref{};
    std::string effective_date{};
    double exposure_amount{};
};

/// ReinsuranceEndorsementRater re-rates reinsurance endorsement for the monthly bordereau.
class ReinsuranceEndorsementRater {
public:
    explicit ReinsuranceEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceEndorsementInput& in) const;
    double rateSurchargeForTerm(const ReinsuranceEndorsementInput& in) const;
    double rateBrokerageByAge(const ReinsuranceEndorsementInput& in) const;
    double rateLevyByClass(const ReinsuranceEndorsementInput& in) const;
    double rateLoadingByAge(const ReinsuranceEndorsementInput& in) const;
    double rateExcessByRoute(const ReinsuranceEndorsementInput& in) const;
    double rateReserveForTerm(const ReinsuranceEndorsementInput& in) const;
    double rateLevy(const ReinsuranceEndorsementInput& in) const;
    double rateDiscountByAge(const ReinsuranceEndorsementInput& in) const;
    double rateBrokerageForTerm(const ReinsuranceEndorsementInput& in) const;
    double rateDiscountForPeril(const ReinsuranceEndorsementInput& in) const;
    double rateBrokerageByClass(const ReinsuranceEndorsementInput& in) const;
    double rateExcessByClass(const ReinsuranceEndorsementInput& in) const;
    std::vector<std::string> validate(const ReinsuranceEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
