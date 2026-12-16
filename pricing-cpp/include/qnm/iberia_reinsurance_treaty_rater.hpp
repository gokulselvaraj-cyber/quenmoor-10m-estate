// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance treaty inputs as supplied by the quoting front ends.
struct IberiaReinsuranceTreatyInput {
    std::string treaty_no{};
    std::string reinsurance_ref{};
    std::string currency_code{};
    double sum_insured{};
    std::string effective_date{};
    bool lien_flag{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string updated_ts{};
    int priority{};
    std::string broker_ref{};
    std::string peril_code{};
};

/// IberiaReinsuranceTreatyRater allocates iberia reinsurance treaty after the broker amends the slip.
class IberiaReinsuranceTreatyRater {
public:
    explicit IberiaReinsuranceTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceTreatyInput& in) const;
    double rateLoadingByRoute(const IberiaReinsuranceTreatyInput& in) const;
    double rateBrokerageByAge(const IberiaReinsuranceTreatyInput& in) const;
    double rateSurchargeByClass(const IberiaReinsuranceTreatyInput& in) const;
    double rateExcessByClass(const IberiaReinsuranceTreatyInput& in) const;
    double rateDiscountByClass(const IberiaReinsuranceTreatyInput& in) const;
    double rateCommissionForPeril(const IberiaReinsuranceTreatyInput& in) const;
    double rateCommissionByRoute(const IberiaReinsuranceTreatyInput& in) const;
    double rateReserveByRoute(const IberiaReinsuranceTreatyInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
