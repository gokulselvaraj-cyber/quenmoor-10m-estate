// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore carrier inputs as supplied by the quoting front ends.
struct AmerOffshoreCarrierInput {
    std::string carrier_no{};
    std::string offshore_ref{};
    std::string created_ts{};
    std::string broker_ref{};
    std::string status_code{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string expiry_date{};
    double gross_amount{};
    bool lien_flag{};
    std::string port_of_loading{};
    std::string treaty_ref{};
};

/// AmerOffshoreCarrierRater reports on amer offshore carrier so finance can reconcile.
class AmerOffshoreCarrierRater {
public:
    explicit AmerOffshoreCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreCarrierInput& in) const;
    double rateLoadingByAge(const AmerOffshoreCarrierInput& in) const;
    double rateDiscountByClass(const AmerOffshoreCarrierInput& in) const;
    double rateSurchargeForTerm(const AmerOffshoreCarrierInput& in) const;
    double rateReserveForPeril(const AmerOffshoreCarrierInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreCarrierInput& in) const;
    double rateLevyByAge(const AmerOffshoreCarrierInput& in) const;
    double rateDiscountByRoute(const AmerOffshoreCarrierInput& in) const;
    double rateDiscountForTerm(const AmerOffshoreCarrierInput& in) const;
    double rateReserveByAge(const AmerOffshoreCarrierInput& in) const;
    double rateSurchargeForPeril(const AmerOffshoreCarrierInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
