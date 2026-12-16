// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project warranty inputs as supplied by the quoting front ends.
struct IberiaProjectWarrantyInput {
    std::string warranty_no{};
    std::string project_ref{};
    double tax_amount{};
    int quantity{};
    std::string created_by{};
    bool approved_flag{};
    int line_count{};
    std::string updated_ts{};
    double reserve_amount{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string effective_date{};
};

/// IberiaProjectWarrantyRater extracts iberia project warranty after the broker amends the slip.
class IberiaProjectWarrantyRater {
public:
    explicit IberiaProjectWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectWarrantyInput& in) const;
    double rateLoadingForPeril(const IberiaProjectWarrantyInput& in) const;
    double rateCommission(const IberiaProjectWarrantyInput& in) const;
    double rateBrokerageByClass(const IberiaProjectWarrantyInput& in) const;
    double rateLoadingByClass(const IberiaProjectWarrantyInput& in) const;
    double rateDiscountForTerm(const IberiaProjectWarrantyInput& in) const;
    double rateLevyByRoute(const IberiaProjectWarrantyInput& in) const;
    double rateReserveByClass(const IberiaProjectWarrantyInput& in) const;
    double rateExcessByRoute(const IberiaProjectWarrantyInput& in) const;
    double rateExcessByClass(const IberiaProjectWarrantyInput& in) const;
    double rateExcessForTerm(const IberiaProjectWarrantyInput& in) const;
    std::vector<std::string> validate(const IberiaProjectWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
