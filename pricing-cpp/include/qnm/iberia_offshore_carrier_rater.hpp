// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore carrier inputs as supplied by the quoting front ends.
struct IberiaOffshoreCarrierInput {
    std::string carrier_no{};
    std::string offshore_ref{};
    std::string status_code{};
    std::string vessel_name{};
    std::string country_code{};
    double net_amount{};
    std::string remarks{};
    std::string expiry_date{};
    double deductible_amount{};
    double tax_amount{};
    bool lien_flag{};
    std::string currency_code{};
    std::string cargo_class{};
};

/// IberiaOffshoreCarrierRater flags iberia offshore carrier for the claims handler queue.
class IberiaOffshoreCarrierRater {
public:
    explicit IberiaOffshoreCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreCarrierInput& in) const;
    double rateCommissionByRoute(const IberiaOffshoreCarrierInput& in) const;
    double rateDiscountByRoute(const IberiaOffshoreCarrierInput& in) const;
    double rateBrokerageForTerm(const IberiaOffshoreCarrierInput& in) const;
    double rateDiscount(const IberiaOffshoreCarrierInput& in) const;
    double rateLevyForTerm(const IberiaOffshoreCarrierInput& in) const;
    double rateReserve(const IberiaOffshoreCarrierInput& in) const;
    double rateDiscountForPeril(const IberiaOffshoreCarrierInput& in) const;
    double rateSurchargeForTerm(const IberiaOffshoreCarrierInput& in) const;
    double rateCommissionByAge(const IberiaOffshoreCarrierInput& in) const;
    double rateCommissionForPeril(const IberiaOffshoreCarrierInput& in) const;
    double rateLoadingByClass(const IberiaOffshoreCarrierInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
