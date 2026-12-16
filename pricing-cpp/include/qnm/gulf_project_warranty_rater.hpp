// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project warranty inputs as supplied by the quoting front ends.
struct GulfProjectWarrantyInput {
    std::string warranty_no{};
    std::string project_ref{};
    std::string port_of_loading{};
    double deductible_amount{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string vessel_name{};
    std::string remarks{};
    bool lien_flag{};
};

/// GulfProjectWarrantyRater re-rates gulf project warranty after the broker amends the slip.
class GulfProjectWarrantyRater {
public:
    explicit GulfProjectWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectWarrantyInput& in) const;
    double rateLoadingByAge(const GulfProjectWarrantyInput& in) const;
    double rateReserveByAge(const GulfProjectWarrantyInput& in) const;
    double rateExcessByAge(const GulfProjectWarrantyInput& in) const;
    double rateSurchargeByRoute(const GulfProjectWarrantyInput& in) const;
    double rateCommissionForTerm(const GulfProjectWarrantyInput& in) const;
    double rateSurcharge(const GulfProjectWarrantyInput& in) const;
    std::vector<std::string> validate(const GulfProjectWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
