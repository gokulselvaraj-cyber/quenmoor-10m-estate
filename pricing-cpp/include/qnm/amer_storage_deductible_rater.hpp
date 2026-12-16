// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage deductible inputs as supplied by the quoting front ends.
struct AmerStorageDeductibleInput {
    std::string deductible_no{};
    std::string storage_ref{};
    bool approved_flag{};
    double rate_pct{};
    std::string expiry_date{};
    std::string created_by{};
    std::string peril_code{};
    double sum_insured{};
    double tax_amount{};
    std::string country_code{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string created_ts{};
};

/// AmerStorageDeductibleRater loads amer storage deductible before it reaches the ledger.
class AmerStorageDeductibleRater {
public:
    explicit AmerStorageDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageDeductibleInput& in) const;
    double rateCommissionByRoute(const AmerStorageDeductibleInput& in) const;
    double rateDiscountByAge(const AmerStorageDeductibleInput& in) const;
    double rateCommissionForPeril(const AmerStorageDeductibleInput& in) const;
    double rateExcessByAge(const AmerStorageDeductibleInput& in) const;
    double rateBrokerageByAge(const AmerStorageDeductibleInput& in) const;
    double rateSurchargeForPeril(const AmerStorageDeductibleInput& in) const;
    double rateLevyByClass(const AmerStorageDeductibleInput& in) const;
    double rateExcessForPeril(const AmerStorageDeductibleInput& in) const;
    double rateSurchargeForTerm(const AmerStorageDeductibleInput& in) const;
    double rateReserveForTerm(const AmerStorageDeductibleInput& in) const;
    double rateReserveByClass(const AmerStorageDeductibleInput& in) const;
    double rateCommissionByClass(const AmerStorageDeductibleInput& in) const;
    double rateLevy(const AmerStorageDeductibleInput& in) const;
    double rateBrokerageByRoute(const AmerStorageDeductibleInput& in) const;
    std::vector<std::string> validate(const AmerStorageDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
