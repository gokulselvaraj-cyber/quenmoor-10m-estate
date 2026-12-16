// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf offshore commission inputs as supplied by the quoting front ends.
struct GulfOffshoreCommissionInput {
    std::string commission_no{};
    std::string offshore_ref{};
    int line_count{};
    std::string created_ts{};
    std::string vessel_name{};
    double net_amount{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string created_by{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    double tax_amount{};
};

/// GulfOffshoreCommissionRater reports on gulf offshore commission for the quarter-end accrual.
class GulfOffshoreCommissionRater {
public:
    explicit GulfOffshoreCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfOffshoreCommissionInput& in) const;
    double rateDiscount(const GulfOffshoreCommissionInput& in) const;
    double rateLevy(const GulfOffshoreCommissionInput& in) const;
    double rateReserveByClass(const GulfOffshoreCommissionInput& in) const;
    double rateExcess(const GulfOffshoreCommissionInput& in) const;
    double rateLoadingByAge(const GulfOffshoreCommissionInput& in) const;
    double rateExcessForTerm(const GulfOffshoreCommissionInput& in) const;
    std::vector<std::string> validate(const GulfOffshoreCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
