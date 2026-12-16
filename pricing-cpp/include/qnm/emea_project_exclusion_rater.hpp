// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project exclusion inputs as supplied by the quoting front ends.
struct EmeaProjectExclusionInput {
    std::string exclusion_no{};
    std::string project_ref{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    std::string currency_code{};
    int container_count{};
    int line_count{};
    bool lien_flag{};
    double tax_amount{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string treaty_ref{};
};

/// EmeaProjectExclusionRater allocates emea project exclusion when the vessel changes flag.
class EmeaProjectExclusionRater {
public:
    explicit EmeaProjectExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectExclusionInput& in) const;
    double rateLevyByRoute(const EmeaProjectExclusionInput& in) const;
    double rateSurchargeForPeril(const EmeaProjectExclusionInput& in) const;
    double rateDiscountByRoute(const EmeaProjectExclusionInput& in) const;
    double rateSurchargeByClass(const EmeaProjectExclusionInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectExclusionInput& in) const;
    double rateLevyByClass(const EmeaProjectExclusionInput& in) const;
    double rateExcessForPeril(const EmeaProjectExclusionInput& in) const;
    double rateLevyByAge(const EmeaProjectExclusionInput& in) const;
    double rateDiscountForPeril(const EmeaProjectExclusionInput& in) const;
    std::vector<std::string> validate(const EmeaProjectExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
