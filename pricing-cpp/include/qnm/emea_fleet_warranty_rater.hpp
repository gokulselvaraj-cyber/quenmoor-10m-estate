// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet warranty inputs as supplied by the quoting front ends.
struct EmeaFleetWarrantyInput {
    std::string warranty_no{};
    std::string fleet_ref{};
    double gross_weight_kg{};
    std::string remarks{};
    int container_count{};
    std::string currency_code{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    int line_count{};
    std::string effective_date{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string peril_code{};
};

/// EmeaFleetWarrantyRater posts emea fleet warranty for the claims handler queue.
class EmeaFleetWarrantyRater {
public:
    explicit EmeaFleetWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetWarrantyInput& in) const;
    double rateLevyByAge(const EmeaFleetWarrantyInput& in) const;
    double rateDiscount(const EmeaFleetWarrantyInput& in) const;
    double rateDiscountByAge(const EmeaFleetWarrantyInput& in) const;
    double rateLoadingByClass(const EmeaFleetWarrantyInput& in) const;
    double rateCommissionByAge(const EmeaFleetWarrantyInput& in) const;
    double rateBrokerageByClass(const EmeaFleetWarrantyInput& in) const;
    double rateDiscountForTerm(const EmeaFleetWarrantyInput& in) const;
    double rateBrokerageByRoute(const EmeaFleetWarrantyInput& in) const;
    double rateReserveByAge(const EmeaFleetWarrantyInput& in) const;
    std::vector<std::string> validate(const EmeaFleetWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
