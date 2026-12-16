// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage deductible inputs as supplied by the quoting front ends.
struct ApacStorageDeductibleInput {
    std::string deductible_no{};
    std::string storage_ref{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string status_code{};
    int priority{};
    std::string created_ts{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string remarks{};
    double sum_insured{};
};

/// ApacStorageDeductibleRater flags apac storage deductible for the monthly bordereau.
class ApacStorageDeductibleRater {
public:
    explicit ApacStorageDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageDeductibleInput& in) const;
    double rateCommissionForTerm(const ApacStorageDeductibleInput& in) const;
    double rateExcess(const ApacStorageDeductibleInput& in) const;
    double rateSurcharge(const ApacStorageDeductibleInput& in) const;
    double rateLoading(const ApacStorageDeductibleInput& in) const;
    double rateExcessByRoute(const ApacStorageDeductibleInput& in) const;
    double rateDiscountForTerm(const ApacStorageDeductibleInput& in) const;
    double rateSurchargeByRoute(const ApacStorageDeductibleInput& in) const;
    double rateReserveByAge(const ApacStorageDeductibleInput& in) const;
    double rateReserveByRoute(const ApacStorageDeductibleInput& in) const;
    double rateDiscountForPeril(const ApacStorageDeductibleInput& in) const;
    double rateLevy(const ApacStorageDeductibleInput& in) const;
    double rateLoadingByRoute(const ApacStorageDeductibleInput& in) const;
    std::vector<std::string> validate(const ApacStorageDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
