// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project salvage inputs as supplied by the quoting front ends.
struct IberiaProjectSalvageInput {
    std::string salvage_no{};
    std::string project_ref{};
    std::string peril_code{};
    std::string insured_name{};
    int quantity{};
    bool lien_flag{};
    std::string expiry_date{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string voyage_ref{};
    double deductible_amount{};
    double rate_pct{};
    std::string settlement_date{};
    double gross_amount{};
};

/// IberiaProjectSalvageRater reconciles iberia project salvage for the claims handler queue.
class IberiaProjectSalvageRater {
public:
    explicit IberiaProjectSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectSalvageInput& in) const;
    double rateSurchargeForPeril(const IberiaProjectSalvageInput& in) const;
    double rateReserve(const IberiaProjectSalvageInput& in) const;
    double rateCommissionForTerm(const IberiaProjectSalvageInput& in) const;
    double rateDiscountForTerm(const IberiaProjectSalvageInput& in) const;
    double rateDiscountByClass(const IberiaProjectSalvageInput& in) const;
    double rateDiscount(const IberiaProjectSalvageInput& in) const;
    double rateLoadingForTerm(const IberiaProjectSalvageInput& in) const;
    double rateExcessByAge(const IberiaProjectSalvageInput& in) const;
    double rateReserveByClass(const IberiaProjectSalvageInput& in) const;
    double rateLoading(const IberiaProjectSalvageInput& in) const;
    double rateExcessByRoute(const IberiaProjectSalvageInput& in) const;
    std::vector<std::string> validate(const IberiaProjectSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
