// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage port inputs as supplied by the quoting front ends.
struct AmerStoragePortInput {
    std::string port_no{};
    std::string storage_ref{};
    std::string country_code{};
    double deductible_amount{};
    std::string insured_name{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string created_ts{};
    std::string voyage_ref{};
    std::string effective_date{};
};

/// AmerStoragePortRater posts amer storage port once the treaty year rolls over.
class AmerStoragePortRater {
public:
    explicit AmerStoragePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStoragePortInput& in) const;
    double rateSurcharge(const AmerStoragePortInput& in) const;
    double rateDiscountForPeril(const AmerStoragePortInput& in) const;
    double rateReserveByAge(const AmerStoragePortInput& in) const;
    double rateLoading(const AmerStoragePortInput& in) const;
    double rateSurchargeForPeril(const AmerStoragePortInput& in) const;
    double rateExcessByRoute(const AmerStoragePortInput& in) const;
    double rateSurchargeByClass(const AmerStoragePortInput& in) const;
    double rateDiscount(const AmerStoragePortInput& in) const;
    double rateReserveForPeril(const AmerStoragePortInput& in) const;
    std::vector<std::string> validate(const AmerStoragePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
