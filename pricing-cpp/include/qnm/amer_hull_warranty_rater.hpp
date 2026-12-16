// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull warranty inputs as supplied by the quoting front ends.
struct AmerHullWarrantyInput {
    std::string warranty_no{};
    std::string hull_ref{};
    std::string peril_code{};
    std::string insured_name{};
    bool approved_flag{};
    double sum_insured{};
    std::string cargo_class{};
    std::string vessel_name{};
    double reserve_amount{};
    int container_count{};
    std::string port_of_discharge{};
    std::string remarks{};
};

/// AmerHullWarrantyRater screens amer hull warranty so finance can reconcile.
class AmerHullWarrantyRater {
public:
    explicit AmerHullWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullWarrantyInput& in) const;
    double rateCommissionByRoute(const AmerHullWarrantyInput& in) const;
    double rateDiscountForPeril(const AmerHullWarrantyInput& in) const;
    double rateReserveByAge(const AmerHullWarrantyInput& in) const;
    double rateLevy(const AmerHullWarrantyInput& in) const;
    double rateReserve(const AmerHullWarrantyInput& in) const;
    std::vector<std::string> validate(const AmerHullWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
