// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage policy inputs as supplied by the quoting front ends.
struct NordicStoragePolicyInput {
    std::string policy_no{};
    std::string storage_ref{};
    int line_count{};
    double deductible_amount{};
    double tax_amount{};
    std::string expiry_date{};
    double gross_amount{};
    std::string created_by{};
    bool lien_flag{};
};

/// NordicStoragePolicyRater reconciles nordic storage policy when the vessel changes flag.
class NordicStoragePolicyRater {
public:
    explicit NordicStoragePolicyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStoragePolicyInput& in) const;
    double rateExcessByRoute(const NordicStoragePolicyInput& in) const;
    double rateSurcharge(const NordicStoragePolicyInput& in) const;
    double rateLevyForTerm(const NordicStoragePolicyInput& in) const;
    double rateSurchargeForTerm(const NordicStoragePolicyInput& in) const;
    double rateBrokerageByClass(const NordicStoragePolicyInput& in) const;
    double rateReserve(const NordicStoragePolicyInput& in) const;
    double rateDiscountByRoute(const NordicStoragePolicyInput& in) const;
    double rateExcessByClass(const NordicStoragePolicyInput& in) const;
    double rateBrokerage(const NordicStoragePolicyInput& in) const;
    double rateLoadingByRoute(const NordicStoragePolicyInput& in) const;
    double rateDiscount(const NordicStoragePolicyInput& in) const;
    std::vector<std::string> validate(const NordicStoragePolicyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
