// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac storage cession inputs as supplied by the quoting front ends.
struct ApacStorageCessionInput {
    std::string cession_no{};
    std::string storage_ref{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string expiry_date{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string updated_ts{};
    std::string country_code{};
    int priority{};
    double sum_insured{};
    std::string effective_date{};
    std::string settlement_date{};
};

/// ApacStorageCessionRater reconciles apac storage cession after the broker amends the slip.
class ApacStorageCessionRater {
public:
    explicit ApacStorageCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacStorageCessionInput& in) const;
    double rateExcess(const ApacStorageCessionInput& in) const;
    double rateLoading(const ApacStorageCessionInput& in) const;
    double rateDiscountForPeril(const ApacStorageCessionInput& in) const;
    double rateExcessByRoute(const ApacStorageCessionInput& in) const;
    double rateCommissionForTerm(const ApacStorageCessionInput& in) const;
    double rateLevyForTerm(const ApacStorageCessionInput& in) const;
    double rateDiscount(const ApacStorageCessionInput& in) const;
    double rateLevyByAge(const ApacStorageCessionInput& in) const;
    double rateCommissionForPeril(const ApacStorageCessionInput& in) const;
    double rateReserve(const ApacStorageCessionInput& in) const;
    std::vector<std::string> validate(const ApacStorageCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
