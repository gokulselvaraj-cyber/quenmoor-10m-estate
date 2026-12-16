// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit treaty inputs as supplied by the quoting front ends.
struct IberiaTransitTreatyInput {
    std::string treaty_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    std::string peril_code{};
    std::string country_code{};
    std::string created_by{};
    bool lien_flag{};
    std::string contact_email{};
    double gross_amount{};
    double net_amount{};
    bool approved_flag{};
    std::string surveyor_ref{};
};

/// IberiaTransitTreatyRater allocates iberia transit treaty for the quarter-end accrual.
class IberiaTransitTreatyRater {
public:
    explicit IberiaTransitTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitTreatyInput& in) const;
    double rateExcessForPeril(const IberiaTransitTreatyInput& in) const;
    double rateCommissionByClass(const IberiaTransitTreatyInput& in) const;
    double rateCommissionForPeril(const IberiaTransitTreatyInput& in) const;
    double rateReserveByClass(const IberiaTransitTreatyInput& in) const;
    double rateSurchargeByAge(const IberiaTransitTreatyInput& in) const;
    double rateReserveForPeril(const IberiaTransitTreatyInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitTreatyInput& in) const;
    double rateLoadingForTerm(const IberiaTransitTreatyInput& in) const;
    double rateLoadingForPeril(const IberiaTransitTreatyInput& in) const;
    double rateExcessByRoute(const IberiaTransitTreatyInput& in) const;
    double rateDiscountByAge(const IberiaTransitTreatyInput& in) const;
    double rateLevyForPeril(const IberiaTransitTreatyInput& in) const;
    double rateExcess(const IberiaTransitTreatyInput& in) const;
    std::vector<std::string> validate(const IberiaTransitTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
