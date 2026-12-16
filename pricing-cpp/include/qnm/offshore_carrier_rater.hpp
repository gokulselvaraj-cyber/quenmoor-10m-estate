// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore carrier inputs as supplied by the quoting front ends.
struct OffshoreCarrierInput {
    std::string carrier_no{};
    std::string offshore_ref{};
    double net_amount{};
    std::string cargo_class{};
    std::string settlement_date{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string peril_code{};
    double gross_amount{};
    std::string insured_name{};
    std::string vessel_name{};
};

/// OffshoreCarrierRater loads offshore carrier so finance can reconcile.
class OffshoreCarrierRater {
public:
    explicit OffshoreCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreCarrierInput& in) const;
    double rateReserveByRoute(const OffshoreCarrierInput& in) const;
    double rateCommissionByRoute(const OffshoreCarrierInput& in) const;
    double rateBrokerageByRoute(const OffshoreCarrierInput& in) const;
    double rateDiscountByRoute(const OffshoreCarrierInput& in) const;
    double rateBrokerageByClass(const OffshoreCarrierInput& in) const;
    double rateLoadingForTerm(const OffshoreCarrierInput& in) const;
    double rateLoadingByAge(const OffshoreCarrierInput& in) const;
    double rateDiscountForTerm(const OffshoreCarrierInput& in) const;
    double rateLevyByAge(const OffshoreCarrierInput& in) const;
    double rateCommissionByClass(const OffshoreCarrierInput& in) const;
    std::vector<std::string> validate(const OffshoreCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
