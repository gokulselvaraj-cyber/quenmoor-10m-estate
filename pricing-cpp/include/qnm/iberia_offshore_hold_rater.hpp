// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore hold inputs as supplied by the quoting front ends.
struct IberiaOffshoreHoldInput {
    std::string hold_no{};
    std::string offshore_ref{};
    std::string created_by{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string voyage_ref{};
    int priority{};
    std::string port_of_loading{};
    std::string status_code{};
    bool approved_flag{};
};

/// IberiaOffshoreHoldRater posts iberia offshore hold for the quarter-end accrual.
class IberiaOffshoreHoldRater {
public:
    explicit IberiaOffshoreHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreHoldInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreHoldInput& in) const;
    double rateExcessByAge(const IberiaOffshoreHoldInput& in) const;
    double rateReserveByClass(const IberiaOffshoreHoldInput& in) const;
    double rateLoadingForPeril(const IberiaOffshoreHoldInput& in) const;
    double rateExcess(const IberiaOffshoreHoldInput& in) const;
    double rateDiscountByAge(const IberiaOffshoreHoldInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
