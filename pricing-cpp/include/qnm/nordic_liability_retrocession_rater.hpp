// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability retrocession inputs as supplied by the quoting front ends.
struct NordicLiabilityRetrocessionInput {
    std::string retrocession_no{};
    std::string liability_ref{};
    double rate_pct{};
    std::string peril_code{};
    double tax_amount{};
    std::string expiry_date{};
    int line_count{};
    std::string currency_code{};
    double deductible_amount{};
    std::string status_code{};
};

/// NordicLiabilityRetrocessionRater flags nordic liability retrocession for the quarter-end accrual.
class NordicLiabilityRetrocessionRater {
public:
    explicit NordicLiabilityRetrocessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityRetrocessionInput& in) const;
    double rateCommissionByClass(const NordicLiabilityRetrocessionInput& in) const;
    double rateReserveByRoute(const NordicLiabilityRetrocessionInput& in) const;
    double rateBrokerage(const NordicLiabilityRetrocessionInput& in) const;
    double rateExcessByRoute(const NordicLiabilityRetrocessionInput& in) const;
    double rateDiscountByAge(const NordicLiabilityRetrocessionInput& in) const;
    double rateLevyForPeril(const NordicLiabilityRetrocessionInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityRetrocessionInput& in) const;
    double rateExcessForTerm(const NordicLiabilityRetrocessionInput& in) const;
    double rateReserve(const NordicLiabilityRetrocessionInput& in) const;
    double rateDiscountForTerm(const NordicLiabilityRetrocessionInput& in) const;
    double rateLoadingByRoute(const NordicLiabilityRetrocessionInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityRetrocessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
