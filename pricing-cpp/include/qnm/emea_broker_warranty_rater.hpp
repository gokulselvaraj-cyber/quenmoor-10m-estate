// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker warranty inputs as supplied by the quoting front ends.
struct EmeaBrokerWarrantyInput {
    std::string warranty_no{};
    std::string broker_ref{};
    int quantity{};
    int line_count{};
    std::string remarks{};
    double tax_amount{};
    std::string cargo_class{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string created_by{};
    bool cancelled_flag{};
};

/// EmeaBrokerWarrantyRater recalculates emea broker warranty once the treaty year rolls over.
class EmeaBrokerWarrantyRater {
public:
    explicit EmeaBrokerWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerWarrantyInput& in) const;
    double rateReserveByAge(const EmeaBrokerWarrantyInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerWarrantyInput& in) const;
    double rateSurcharge(const EmeaBrokerWarrantyInput& in) const;
    double rateLoadingByClass(const EmeaBrokerWarrantyInput& in) const;
    double rateDiscountForTerm(const EmeaBrokerWarrantyInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
