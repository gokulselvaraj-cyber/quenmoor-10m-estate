// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project warranty inputs as supplied by the quoting front ends.
struct NordicProjectWarrantyInput {
    std::string warranty_no{};
    std::string project_ref{};
    std::string created_ts{};
    int container_count{};
    std::string updated_ts{};
    std::string status_code{};
    int priority{};
    int quantity{};
    double tax_amount{};
    double deductible_amount{};
    std::string contact_email{};
    std::string created_by{};
    std::string insured_name{};
    std::string country_code{};
};

/// NordicProjectWarrantyRater recalculates nordic project warranty for the quarter-end accrual.
class NordicProjectWarrantyRater {
public:
    explicit NordicProjectWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectWarrantyInput& in) const;
    double rateCommissionByClass(const NordicProjectWarrantyInput& in) const;
    double rateSurchargeForPeril(const NordicProjectWarrantyInput& in) const;
    double rateLoading(const NordicProjectWarrantyInput& in) const;
    double rateCommissionForPeril(const NordicProjectWarrantyInput& in) const;
    double rateBrokerageByClass(const NordicProjectWarrantyInput& in) const;
    double rateReserveForTerm(const NordicProjectWarrantyInput& in) const;
    double rateLoadingForTerm(const NordicProjectWarrantyInput& in) const;
    double rateSurchargeForTerm(const NordicProjectWarrantyInput& in) const;
    double rateExcessForPeril(const NordicProjectWarrantyInput& in) const;
    double rateReserveByClass(const NordicProjectWarrantyInput& in) const;
    double rateBrokerage(const NordicProjectWarrantyInput& in) const;
    double rateDiscountByClass(const NordicProjectWarrantyInput& in) const;
    std::vector<std::string> validate(const NordicProjectWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
