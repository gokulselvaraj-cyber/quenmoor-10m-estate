// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland treaty inputs as supplied by the quoting front ends.
struct AmerInlandTreatyInput {
    std::string treaty_no{};
    std::string inland_ref{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string remarks{};
    std::string peril_code{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string vessel_name{};
    double gross_amount{};
    std::string status_code{};
};

/// AmerInlandTreatyRater validates amer inland treaty when the vessel changes flag.
class AmerInlandTreatyRater {
public:
    explicit AmerInlandTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandTreatyInput& in) const;
    double rateCommissionForPeril(const AmerInlandTreatyInput& in) const;
    double rateLoadingForPeril(const AmerInlandTreatyInput& in) const;
    double rateSurchargeByClass(const AmerInlandTreatyInput& in) const;
    double rateSurcharge(const AmerInlandTreatyInput& in) const;
    double rateLoadingByClass(const AmerInlandTreatyInput& in) const;
    double rateDiscount(const AmerInlandTreatyInput& in) const;
    std::vector<std::string> validate(const AmerInlandTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
