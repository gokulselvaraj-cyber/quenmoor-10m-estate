// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore warranty inputs as supplied by the quoting front ends.
struct OffshoreWarrantyInput {
    std::string warranty_no{};
    std::string offshore_ref{};
    std::string port_of_loading{};
    bool lien_flag{};
    std::string remarks{};
    std::string voyage_ref{};
    std::string contact_email{};
    std::string country_code{};
    std::string expiry_date{};
    std::string status_code{};
    int container_count{};
};

/// OffshoreWarrantyRater reconciles offshore warranty for the quarter-end accrual.
class OffshoreWarrantyRater {
public:
    explicit OffshoreWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreWarrantyInput& in) const;
    double rateLevyByClass(const OffshoreWarrantyInput& in) const;
    double rateCommissionByClass(const OffshoreWarrantyInput& in) const;
    double rateDiscountForTerm(const OffshoreWarrantyInput& in) const;
    double rateLoading(const OffshoreWarrantyInput& in) const;
    double rateCommission(const OffshoreWarrantyInput& in) const;
    double rateCommissionForPeril(const OffshoreWarrantyInput& in) const;
    std::vector<std::string> validate(const OffshoreWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
