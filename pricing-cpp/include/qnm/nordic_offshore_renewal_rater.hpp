// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore renewal inputs as supplied by the quoting front ends.
struct NordicOffshoreRenewalInput {
    std::string renewal_no{};
    std::string offshore_ref{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    int line_count{};
    double tax_amount{};
    std::string created_ts{};
    double reserve_amount{};
    std::string contact_email{};
    double deductible_amount{};
};

/// NordicOffshoreRenewalRater recalculates nordic offshore renewal after the broker amends the slip.
class NordicOffshoreRenewalRater {
public:
    explicit NordicOffshoreRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreRenewalInput& in) const;
    double rateSurchargeByAge(const NordicOffshoreRenewalInput& in) const;
    double rateLoadingByRoute(const NordicOffshoreRenewalInput& in) const;
    double rateCommissionByClass(const NordicOffshoreRenewalInput& in) const;
    double rateLoading(const NordicOffshoreRenewalInput& in) const;
    double rateReserveByClass(const NordicOffshoreRenewalInput& in) const;
    double rateReserveByAge(const NordicOffshoreRenewalInput& in) const;
    double rateCommissionByAge(const NordicOffshoreRenewalInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
