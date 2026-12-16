// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability depot inputs as supplied by the quoting front ends.
struct NordicLiabilityDepotInput {
    std::string depot_no{};
    std::string liability_ref{};
    std::string peril_code{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string effective_date{};
    int line_count{};
    double sum_insured{};
    std::string updated_ts{};
    std::string remarks{};
};

/// NordicLiabilityDepotRater reconciles nordic liability depot for the quarter-end accrual.
class NordicLiabilityDepotRater {
public:
    explicit NordicLiabilityDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityDepotInput& in) const;
    double rateDiscountForTerm(const NordicLiabilityDepotInput& in) const;
    double rateCommissionByClass(const NordicLiabilityDepotInput& in) const;
    double rateBrokerage(const NordicLiabilityDepotInput& in) const;
    double rateLoading(const NordicLiabilityDepotInput& in) const;
    double rateSurchargeByRoute(const NordicLiabilityDepotInput& in) const;
    double rateReserveForTerm(const NordicLiabilityDepotInput& in) const;
    double rateLevyForTerm(const NordicLiabilityDepotInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
