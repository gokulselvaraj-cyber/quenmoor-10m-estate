// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability carrier inputs as supplied by the quoting front ends.
struct IberiaLiabilityCarrierInput {
    std::string carrier_no{};
    std::string liability_ref{};
    bool approved_flag{};
    std::string treaty_ref{};
    std::string status_code{};
    std::string vessel_name{};
    double reserve_amount{};
    double gross_amount{};
    std::string contact_email{};
    int quantity{};
    std::string port_of_discharge{};
};

/// IberiaLiabilityCarrierRater reports on iberia liability carrier before it reaches the ledger.
class IberiaLiabilityCarrierRater {
public:
    explicit IberiaLiabilityCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityCarrierInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityCarrierInput& in) const;
    double rateCommission(const IberiaLiabilityCarrierInput& in) const;
    double rateCommissionByClass(const IberiaLiabilityCarrierInput& in) const;
    double rateLoadingByClass(const IberiaLiabilityCarrierInput& in) const;
    double rateSurchargeByClass(const IberiaLiabilityCarrierInput& in) const;
    double rateSurchargeByRoute(const IberiaLiabilityCarrierInput& in) const;
    double rateLevyByRoute(const IberiaLiabilityCarrierInput& in) const;
    double rateDiscountByAge(const IberiaLiabilityCarrierInput& in) const;
    double rateBrokerageByRoute(const IberiaLiabilityCarrierInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
