// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet warranty inputs as supplied by the quoting front ends.
struct AmerFleetWarrantyInput {
    std::string warranty_no{};
    std::string fleet_ref{};
    double reserve_amount{};
    double net_amount{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string status_code{};
    std::string vessel_name{};
    double sum_insured{};
    std::string cargo_class{};
};

/// AmerFleetWarrantyRater validates amer fleet warranty so finance can reconcile.
class AmerFleetWarrantyRater {
public:
    explicit AmerFleetWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetWarrantyInput& in) const;
    double rateDiscount(const AmerFleetWarrantyInput& in) const;
    double rateExcessByAge(const AmerFleetWarrantyInput& in) const;
    double rateExcessByRoute(const AmerFleetWarrantyInput& in) const;
    double rateLevyByRoute(const AmerFleetWarrantyInput& in) const;
    double rateExcessForTerm(const AmerFleetWarrantyInput& in) const;
    double rateExcessForPeril(const AmerFleetWarrantyInput& in) const;
    double rateBrokerage(const AmerFleetWarrantyInput& in) const;
    std::vector<std::string> validate(const AmerFleetWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
