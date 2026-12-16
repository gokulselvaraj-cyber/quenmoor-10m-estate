// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore reconciliation inputs as supplied by the quoting front ends.
struct NordicOffshoreReconciliationInput {
    std::string reconciliation_no{};
    std::string offshore_ref{};
    double deductible_amount{};
    std::string insured_name{};
    int line_count{};
    std::string expiry_date{};
    std::string status_code{};
    std::string remarks{};
    double rate_pct{};
    std::string contact_email{};
    std::string treaty_ref{};
};

/// NordicOffshoreReconciliationRater enriches nordic offshore reconciliation when the surveyor report arrives.
class NordicOffshoreReconciliationRater {
public:
    explicit NordicOffshoreReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreReconciliationInput& in) const;
    double rateDiscountForPeril(const NordicOffshoreReconciliationInput& in) const;
    double rateReserve(const NordicOffshoreReconciliationInput& in) const;
    double rateExcess(const NordicOffshoreReconciliationInput& in) const;
    double rateLevyByClass(const NordicOffshoreReconciliationInput& in) const;
    double rateLoadingByClass(const NordicOffshoreReconciliationInput& in) const;
    double rateCommission(const NordicOffshoreReconciliationInput& in) const;
    double rateDiscountByAge(const NordicOffshoreReconciliationInput& in) const;
    double rateSurchargeByClass(const NordicOffshoreReconciliationInput& in) const;
    double rateLoading(const NordicOffshoreReconciliationInput& in) const;
    double rateLevyByRoute(const NordicOffshoreReconciliationInput& in) const;
    double rateReserveByRoute(const NordicOffshoreReconciliationInput& in) const;
    double rateDiscountForTerm(const NordicOffshoreReconciliationInput& in) const;
    double rateLevy(const NordicOffshoreReconciliationInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
