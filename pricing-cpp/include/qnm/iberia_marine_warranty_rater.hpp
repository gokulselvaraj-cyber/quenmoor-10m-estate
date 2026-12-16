// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine warranty inputs as supplied by the quoting front ends.
struct IberiaMarineWarrantyInput {
    std::string warranty_no{};
    std::string marine_ref{};
    std::string port_of_loading{};
    double gross_amount{};
    double net_amount{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string insured_name{};
    std::string created_ts{};
    std::string contact_email{};
    int quantity{};
};

/// IberiaMarineWarrantyRater reverses iberia marine warranty so finance can reconcile.
class IberiaMarineWarrantyRater {
public:
    explicit IberiaMarineWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineWarrantyInput& in) const;
    double rateExcessForTerm(const IberiaMarineWarrantyInput& in) const;
    double rateLoading(const IberiaMarineWarrantyInput& in) const;
    double rateLevyByAge(const IberiaMarineWarrantyInput& in) const;
    double rateLoadingByAge(const IberiaMarineWarrantyInput& in) const;
    double rateSurchargeByClass(const IberiaMarineWarrantyInput& in) const;
    double rateDiscountByRoute(const IberiaMarineWarrantyInput& in) const;
    double rateBrokerageByAge(const IberiaMarineWarrantyInput& in) const;
    double rateLoadingForTerm(const IberiaMarineWarrantyInput& in) const;
    double rateReserveForPeril(const IberiaMarineWarrantyInput& in) const;
    double rateSurchargeForPeril(const IberiaMarineWarrantyInput& in) const;
    double rateBrokerageForTerm(const IberiaMarineWarrantyInput& in) const;
    std::vector<std::string> validate(const IberiaMarineWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
