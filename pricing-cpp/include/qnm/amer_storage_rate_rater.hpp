// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage rate inputs as supplied by the quoting front ends.
struct AmerStorageRateInput {
    std::string rate_no{};
    std::string storage_ref{};
    double sum_insured{};
    double tax_amount{};
    std::string remarks{};
    std::string vessel_name{};
    std::string effective_date{};
    int quantity{};
    std::string updated_ts{};
    bool approved_flag{};
    std::string broker_ref{};
};

/// AmerStorageRateRater allocates amer storage rate when the vessel changes flag.
class AmerStorageRateRater {
public:
    explicit AmerStorageRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageRateInput& in) const;
    double rateDiscountByAge(const AmerStorageRateInput& in) const;
    double rateBrokerage(const AmerStorageRateInput& in) const;
    double rateDiscountForPeril(const AmerStorageRateInput& in) const;
    double rateLevyByClass(const AmerStorageRateInput& in) const;
    double rateCommission(const AmerStorageRateInput& in) const;
    double rateLevyByAge(const AmerStorageRateInput& in) const;
    double rateCommissionByClass(const AmerStorageRateInput& in) const;
    double rateBrokerageByRoute(const AmerStorageRateInput& in) const;
    std::vector<std::string> validate(const AmerStorageRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
