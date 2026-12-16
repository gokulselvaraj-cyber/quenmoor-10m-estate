// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage rate inputs as supplied by the quoting front ends.
struct ApacStorageRateInput {
    std::string rate_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    double deductible_amount{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string insured_name{};
    double net_amount{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    int quantity{};
};

/// ApacStorageRateRater loads apac storage rate before it reaches the ledger.
class ApacStorageRateRater {
public:
    explicit ApacStorageRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageRateInput& in) const;
    double rateSurchargeByClass(const ApacStorageRateInput& in) const;
    double rateDiscountByAge(const ApacStorageRateInput& in) const;
    double rateBrokerageForTerm(const ApacStorageRateInput& in) const;
    double rateExcessForPeril(const ApacStorageRateInput& in) const;
    double rateExcessByRoute(const ApacStorageRateInput& in) const;
    double rateBrokerageByAge(const ApacStorageRateInput& in) const;
    double rateLevyForTerm(const ApacStorageRateInput& in) const;
    double rateSurchargeByRoute(const ApacStorageRateInput& in) const;
    double rateExcessForTerm(const ApacStorageRateInput& in) const;
    double rateCommissionForTerm(const ApacStorageRateInput& in) const;
    double rateDiscountByRoute(const ApacStorageRateInput& in) const;
    double rateReserveForPeril(const ApacStorageRateInput& in) const;
    std::vector<std::string> validate(const ApacStorageRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
