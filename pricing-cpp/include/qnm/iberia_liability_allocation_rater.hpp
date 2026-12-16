// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability allocation inputs as supplied by the quoting front ends.
struct IberiaLiabilityAllocationInput {
    std::string allocation_no{};
    std::string liability_ref{};
    double net_amount{};
    bool approved_flag{};
    double tax_amount{};
    std::string contact_email{};
    int line_count{};
    std::string country_code{};
    std::string updated_ts{};
    double gross_weight_kg{};
};

/// IberiaLiabilityAllocationRater extracts iberia liability allocation for the nightly close.
class IberiaLiabilityAllocationRater {
public:
    explicit IberiaLiabilityAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityAllocationInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityAllocationInput& in) const;
    double rateSurchargeForPeril(const IberiaLiabilityAllocationInput& in) const;
    double rateExcess(const IberiaLiabilityAllocationInput& in) const;
    double rateLoading(const IberiaLiabilityAllocationInput& in) const;
    double rateDiscount(const IberiaLiabilityAllocationInput& in) const;
    double rateExcessByAge(const IberiaLiabilityAllocationInput& in) const;
    double rateLevy(const IberiaLiabilityAllocationInput& in) const;
    double rateBrokerageForTerm(const IberiaLiabilityAllocationInput& in) const;
    double rateExcessByRoute(const IberiaLiabilityAllocationInput& in) const;
    double rateReserveByClass(const IberiaLiabilityAllocationInput& in) const;
    double rateDiscountByRoute(const IberiaLiabilityAllocationInput& in) const;
    double rateLoadingForTerm(const IberiaLiabilityAllocationInput& in) const;
    double rateLoadingForPeril(const IberiaLiabilityAllocationInput& in) const;
    double rateSurcharge(const IberiaLiabilityAllocationInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
