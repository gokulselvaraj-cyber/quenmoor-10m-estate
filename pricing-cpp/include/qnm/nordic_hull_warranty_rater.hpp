// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull warranty inputs as supplied by the quoting front ends.
struct NordicHullWarrantyInput {
    std::string warranty_no{};
    std::string hull_ref{};
    std::string broker_ref{};
    std::string effective_date{};
    int container_count{};
    double rate_pct{};
    std::string expiry_date{};
    int priority{};
    double reserve_amount{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string contact_email{};
};

/// NordicHullWarrantyRater loads nordic hull warranty when the surveyor report arrives.
class NordicHullWarrantyRater {
public:
    explicit NordicHullWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullWarrantyInput& in) const;
    double rateExcessByAge(const NordicHullWarrantyInput& in) const;
    double rateDiscountForPeril(const NordicHullWarrantyInput& in) const;
    double rateExcessForPeril(const NordicHullWarrantyInput& in) const;
    double rateDiscountByRoute(const NordicHullWarrantyInput& in) const;
    double rateCommissionByAge(const NordicHullWarrantyInput& in) const;
    std::vector<std::string> validate(const NordicHullWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
