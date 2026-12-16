// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore warranty inputs as supplied by the quoting front ends.
struct IberiaOffshoreWarrantyInput {
    std::string warranty_no{};
    std::string offshore_ref{};
    bool approved_flag{};
    std::string insured_name{};
    std::string settlement_date{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string cargo_class{};
    double tax_amount{};
    double net_amount{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string remarks{};
};

/// IberiaOffshoreWarrantyRater reports on iberia offshore warranty when the vessel changes flag.
class IberiaOffshoreWarrantyRater {
public:
    explicit IberiaOffshoreWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreWarrantyInput& in) const;
    double rateCommissionByAge(const IberiaOffshoreWarrantyInput& in) const;
    double rateBrokerageByClass(const IberiaOffshoreWarrantyInput& in) const;
    double rateCommissionByRoute(const IberiaOffshoreWarrantyInput& in) const;
    double rateDiscountByRoute(const IberiaOffshoreWarrantyInput& in) const;
    double rateReserveByClass(const IberiaOffshoreWarrantyInput& in) const;
    double rateExcessForTerm(const IberiaOffshoreWarrantyInput& in) const;
    double rateBrokerageByRoute(const IberiaOffshoreWarrantyInput& in) const;
    double rateDiscountForPeril(const IberiaOffshoreWarrantyInput& in) const;
    double rateExcessByAge(const IberiaOffshoreWarrantyInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreWarrantyInput& in) const;
    double rateReserveForTerm(const IberiaOffshoreWarrantyInput& in) const;
    double rateLoading(const IberiaOffshoreWarrantyInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreWarrantyInput& in) const;
    double rateReserveForPeril(const IberiaOffshoreWarrantyInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
