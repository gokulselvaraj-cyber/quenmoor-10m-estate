// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage commission inputs as supplied by the quoting front ends.
struct AmerStorageCommissionInput {
    std::string commission_no{};
    std::string storage_ref{};
    std::string port_of_discharge{};
    int line_count{};
    std::string country_code{};
    std::string peril_code{};
    std::string settlement_date{};
    double sum_insured{};
    double rate_pct{};
    std::string updated_ts{};
    std::string remarks{};
    double tax_amount{};
};

/// AmerStorageCommissionRater enriches amer storage commission once the treaty year rolls over.
class AmerStorageCommissionRater {
public:
    explicit AmerStorageCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageCommissionInput& in) const;
    double rateDiscountByClass(const AmerStorageCommissionInput& in) const;
    double rateExcessByAge(const AmerStorageCommissionInput& in) const;
    double rateCommissionByRoute(const AmerStorageCommissionInput& in) const;
    double rateReserveForPeril(const AmerStorageCommissionInput& in) const;
    double rateBrokerageForPeril(const AmerStorageCommissionInput& in) const;
    double rateBrokerageByClass(const AmerStorageCommissionInput& in) const;
    double rateExcessForTerm(const AmerStorageCommissionInput& in) const;
    double rateBrokerageByAge(const AmerStorageCommissionInput& in) const;
    double rateDiscountByAge(const AmerStorageCommissionInput& in) const;
    double rateDiscountForPeril(const AmerStorageCommissionInput& in) const;
    double rateLoadingByClass(const AmerStorageCommissionInput& in) const;
    double rateSurchargeByClass(const AmerStorageCommissionInput& in) const;
    double rateDiscountForTerm(const AmerStorageCommissionInput& in) const;
    std::vector<std::string> validate(const AmerStorageCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
