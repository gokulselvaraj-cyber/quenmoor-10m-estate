// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker warranty inputs as supplied by the quoting front ends.
struct IberiaBrokerWarrantyInput {
    std::string warranty_no{};
    std::string broker_ref{};
    double net_amount{};
    double gross_amount{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string created_by{};
    int line_count{};
    std::string peril_code{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string remarks{};
};

/// IberiaBrokerWarrantyRater re-rates iberia broker warranty after the broker amends the slip.
class IberiaBrokerWarrantyRater {
public:
    explicit IberiaBrokerWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerWarrantyInput& in) const;
    double rateLevyByRoute(const IberiaBrokerWarrantyInput& in) const;
    double rateBrokerageByClass(const IberiaBrokerWarrantyInput& in) const;
    double rateReserveByAge(const IberiaBrokerWarrantyInput& in) const;
    double rateExcess(const IberiaBrokerWarrantyInput& in) const;
    double rateExcessByClass(const IberiaBrokerWarrantyInput& in) const;
    double rateDiscountByClass(const IberiaBrokerWarrantyInput& in) const;
    double rateCommissionForTerm(const IberiaBrokerWarrantyInput& in) const;
    double rateLoadingByAge(const IberiaBrokerWarrantyInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerWarrantyInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
