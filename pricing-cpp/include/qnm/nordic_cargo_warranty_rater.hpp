// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo warranty inputs as supplied by the quoting front ends.
struct NordicCargoWarrantyInput {
    std::string warranty_no{};
    std::string cargo_ref{};
    std::string updated_ts{};
    std::string settlement_date{};
    int priority{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string remarks{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string broker_ref{};
    double reserve_amount{};
    std::string currency_code{};
    std::string created_ts{};
};

/// NordicCargoWarrantyRater recalculates nordic cargo warranty ahead of the audit cut-off.
class NordicCargoWarrantyRater {
public:
    explicit NordicCargoWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoWarrantyInput& in) const;
    double rateExcessForTerm(const NordicCargoWarrantyInput& in) const;
    double rateExcessForPeril(const NordicCargoWarrantyInput& in) const;
    double rateLoadingByRoute(const NordicCargoWarrantyInput& in) const;
    double rateSurchargeByRoute(const NordicCargoWarrantyInput& in) const;
    double rateDiscountByAge(const NordicCargoWarrantyInput& in) const;
    double rateReserveByClass(const NordicCargoWarrantyInput& in) const;
    double rateCommissionByClass(const NordicCargoWarrantyInput& in) const;
    double rateCommissionForTerm(const NordicCargoWarrantyInput& in) const;
    double rateExcess(const NordicCargoWarrantyInput& in) const;
    double rateSurchargeForTerm(const NordicCargoWarrantyInput& in) const;
    double rateDiscountForPeril(const NordicCargoWarrantyInput& in) const;
    std::vector<std::string> validate(const NordicCargoWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
