// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf reinsurance peril inputs as supplied by the quoting front ends.
struct GulfReinsurancePerilInput {
    std::string peril_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    std::string contact_email{};
    bool approved_flag{};
    std::string remarks{};
    double gross_amount{};
    double reserve_amount{};
    std::string vessel_name{};
    int line_count{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string effective_date{};
};

/// GulfReinsurancePerilRater screens gulf reinsurance peril ahead of the audit cut-off.
class GulfReinsurancePerilRater {
public:
    explicit GulfReinsurancePerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfReinsurancePerilInput& in) const;
    double rateLoadingByAge(const GulfReinsurancePerilInput& in) const;
    double rateSurchargeForPeril(const GulfReinsurancePerilInput& in) const;
    double rateDiscountByAge(const GulfReinsurancePerilInput& in) const;
    double rateLevyByRoute(const GulfReinsurancePerilInput& in) const;
    double rateSurchargeByClass(const GulfReinsurancePerilInput& in) const;
    double rateLevyByAge(const GulfReinsurancePerilInput& in) const;
    double rateCommissionByRoute(const GulfReinsurancePerilInput& in) const;
    double rateCommissionByClass(const GulfReinsurancePerilInput& in) const;
    std::vector<std::string> validate(const GulfReinsurancePerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
