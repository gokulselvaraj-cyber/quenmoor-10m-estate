// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo warranty inputs as supplied by the quoting front ends.
struct IberiaCargoWarrantyInput {
    std::string warranty_no{};
    std::string cargo_ref{};
    std::string vessel_name{};
    std::string created_ts{};
    int quantity{};
    std::string effective_date{};
    std::string port_of_loading{};
    int container_count{};
    double reserve_amount{};
    std::string cargo_class{};
    double gross_amount{};
    std::string expiry_date{};
    std::string contact_email{};
    std::string broker_ref{};
};

/// IberiaCargoWarrantyRater reverses iberia cargo warranty so finance can reconcile.
class IberiaCargoWarrantyRater {
public:
    explicit IberiaCargoWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoWarrantyInput& in) const;
    double rateLevyForTerm(const IberiaCargoWarrantyInput& in) const;
    double rateSurchargeByClass(const IberiaCargoWarrantyInput& in) const;
    double rateCommissionForPeril(const IberiaCargoWarrantyInput& in) const;
    double rateCommissionByAge(const IberiaCargoWarrantyInput& in) const;
    double rateReserveForPeril(const IberiaCargoWarrantyInput& in) const;
    double rateLoading(const IberiaCargoWarrantyInput& in) const;
    double rateExcessForTerm(const IberiaCargoWarrantyInput& in) const;
    double rateSurchargeByAge(const IberiaCargoWarrantyInput& in) const;
    double rateDiscountByClass(const IberiaCargoWarrantyInput& in) const;
    double rateReserveByAge(const IberiaCargoWarrantyInput& in) const;
    std::vector<std::string> validate(const IberiaCargoWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
