// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker warranty inputs as supplied by the quoting front ends.
struct ApacBrokerWarrantyInput {
    std::string warranty_no{};
    std::string broker_ref{};
    double sum_insured{};
    std::string settlement_date{};
    std::string created_ts{};
    int container_count{};
    int line_count{};
    std::string remarks{};
    bool lien_flag{};
    double reserve_amount{};
    int quantity{};
};

/// ApacBrokerWarrantyRater validates apac broker warranty when the vessel changes flag.
class ApacBrokerWarrantyRater {
public:
    explicit ApacBrokerWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerWarrantyInput& in) const;
    double rateBrokerageByClass(const ApacBrokerWarrantyInput& in) const;
    double rateLevy(const ApacBrokerWarrantyInput& in) const;
    double rateCommissionForTerm(const ApacBrokerWarrantyInput& in) const;
    double rateCommissionByRoute(const ApacBrokerWarrantyInput& in) const;
    double rateDiscountByClass(const ApacBrokerWarrantyInput& in) const;
    double rateLoading(const ApacBrokerWarrantyInput& in) const;
    double rateSurcharge(const ApacBrokerWarrantyInput& in) const;
    std::vector<std::string> validate(const ApacBrokerWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
