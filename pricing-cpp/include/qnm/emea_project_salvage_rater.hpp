// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project salvage inputs as supplied by the quoting front ends.
struct EmeaProjectSalvageInput {
    std::string salvage_no{};
    std::string project_ref{};
    std::string currency_code{};
    std::string peril_code{};
    std::string effective_date{};
    std::string created_by{};
    std::string port_of_loading{};
    double gross_amount{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    int container_count{};
    int line_count{};
};

/// EmeaProjectSalvageRater loads emea project salvage when the vessel changes flag.
class EmeaProjectSalvageRater {
public:
    explicit EmeaProjectSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectSalvageInput& in) const;
    double rateExcess(const EmeaProjectSalvageInput& in) const;
    double rateExcessByRoute(const EmeaProjectSalvageInput& in) const;
    double rateDiscountForPeril(const EmeaProjectSalvageInput& in) const;
    double rateCommissionForPeril(const EmeaProjectSalvageInput& in) const;
    double rateLoadingByRoute(const EmeaProjectSalvageInput& in) const;
    double rateSurchargeByAge(const EmeaProjectSalvageInput& in) const;
    double rateLevy(const EmeaProjectSalvageInput& in) const;
    double rateLevyForTerm(const EmeaProjectSalvageInput& in) const;
    double rateLoadingByAge(const EmeaProjectSalvageInput& in) const;
    double rateSurchargeForTerm(const EmeaProjectSalvageInput& in) const;
    double rateReserveForTerm(const EmeaProjectSalvageInput& in) const;
    double rateSurchargeByRoute(const EmeaProjectSalvageInput& in) const;
    double rateDiscountByRoute(const EmeaProjectSalvageInput& in) const;
    double rateExcessByAge(const EmeaProjectSalvageInput& in) const;
    std::vector<std::string> validate(const EmeaProjectSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
