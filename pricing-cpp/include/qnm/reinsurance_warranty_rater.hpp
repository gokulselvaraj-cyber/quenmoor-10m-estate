// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance warranty inputs as supplied by the quoting front ends.
struct ReinsuranceWarrantyInput {
    std::string warranty_no{};
    std::string reinsurance_ref{};
    std::string country_code{};
    bool approved_flag{};
    double tax_amount{};
    std::string peril_code{};
    std::string treaty_ref{};
    double sum_insured{};
    int priority{};
    std::string cargo_class{};
    std::string updated_ts{};
};

/// ReinsuranceWarrantyRater posts reinsurance warranty for sanction screening.
class ReinsuranceWarrantyRater {
public:
    explicit ReinsuranceWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceWarrantyInput& in) const;
    double rateReserveByClass(const ReinsuranceWarrantyInput& in) const;
    double rateBrokerageByRoute(const ReinsuranceWarrantyInput& in) const;
    double rateLevyForPeril(const ReinsuranceWarrantyInput& in) const;
    double rateReserve(const ReinsuranceWarrantyInput& in) const;
    double rateLoadingByAge(const ReinsuranceWarrantyInput& in) const;
    double rateSurchargeByRoute(const ReinsuranceWarrantyInput& in) const;
    double rateBrokerageByClass(const ReinsuranceWarrantyInput& in) const;
    double rateCommissionByRoute(const ReinsuranceWarrantyInput& in) const;
    double rateReserveForTerm(const ReinsuranceWarrantyInput& in) const;
    std::vector<std::string> validate(const ReinsuranceWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
