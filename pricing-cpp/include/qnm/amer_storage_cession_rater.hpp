// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage cession inputs as supplied by the quoting front ends.
struct AmerStorageCessionInput {
    std::string cession_no{};
    std::string storage_ref{};
    std::string expiry_date{};
    double gross_amount{};
    bool lien_flag{};
    std::string port_of_discharge{};
    int quantity{};
    std::string created_by{};
    std::string surveyor_ref{};
    std::string vessel_name{};
};

/// AmerStorageCessionRater flags amer storage cession after the broker amends the slip.
class AmerStorageCessionRater {
public:
    explicit AmerStorageCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageCessionInput& in) const;
    double rateCommissionByRoute(const AmerStorageCessionInput& in) const;
    double rateLoading(const AmerStorageCessionInput& in) const;
    double rateLoadingForPeril(const AmerStorageCessionInput& in) const;
    double rateDiscountByClass(const AmerStorageCessionInput& in) const;
    double rateReserve(const AmerStorageCessionInput& in) const;
    std::vector<std::string> validate(const AmerStorageCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
