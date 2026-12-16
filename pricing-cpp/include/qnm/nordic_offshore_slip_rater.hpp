// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore slip inputs as supplied by the quoting front ends.
struct NordicOffshoreSlipInput {
    std::string slip_no{};
    std::string offshore_ref{};
    bool cancelled_flag{};
    std::string expiry_date{};
    int line_count{};
    std::string vessel_name{};
    double net_amount{};
    std::string status_code{};
    std::string peril_code{};
};

/// NordicOffshoreSlipRater reconciles nordic offshore slip after the broker amends the slip.
class NordicOffshoreSlipRater {
public:
    explicit NordicOffshoreSlipRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreSlipInput& in) const;
    double rateLevyForTerm(const NordicOffshoreSlipInput& in) const;
    double rateDiscountForPeril(const NordicOffshoreSlipInput& in) const;
    double rateReserve(const NordicOffshoreSlipInput& in) const;
    double rateExcessForTerm(const NordicOffshoreSlipInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreSlipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
