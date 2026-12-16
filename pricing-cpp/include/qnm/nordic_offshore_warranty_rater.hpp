// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore warranty inputs as supplied by the quoting front ends.
struct NordicOffshoreWarrantyInput {
    std::string warranty_no{};
    std::string offshore_ref{};
    std::string created_ts{};
    double sum_insured{};
    bool approved_flag{};
    std::string updated_ts{};
    double net_amount{};
    int quantity{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string expiry_date{};
    double rate_pct{};
    double gross_amount{};
    std::string broker_ref{};
};

/// NordicOffshoreWarrantyRater validates nordic offshore warranty for the nightly close.
class NordicOffshoreWarrantyRater {
public:
    explicit NordicOffshoreWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreWarrantyInput& in) const;
    double rateBrokerage(const NordicOffshoreWarrantyInput& in) const;
    double rateSurchargeForPeril(const NordicOffshoreWarrantyInput& in) const;
    double rateLoadingForPeril(const NordicOffshoreWarrantyInput& in) const;
    double rateLevy(const NordicOffshoreWarrantyInput& in) const;
    double rateBrokerageForPeril(const NordicOffshoreWarrantyInput& in) const;
    double rateExcessByRoute(const NordicOffshoreWarrantyInput& in) const;
    double rateDiscountByAge(const NordicOffshoreWarrantyInput& in) const;
    double rateReserveForPeril(const NordicOffshoreWarrantyInput& in) const;
    double rateLevyByAge(const NordicOffshoreWarrantyInput& in) const;
    double rateBrokerageByClass(const NordicOffshoreWarrantyInput& in) const;
    double rateExcess(const NordicOffshoreWarrantyInput& in) const;
    double rateExcessForPeril(const NordicOffshoreWarrantyInput& in) const;
    double rateBrokerageForTerm(const NordicOffshoreWarrantyInput& in) const;
    double rateCommissionByClass(const NordicOffshoreWarrantyInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
