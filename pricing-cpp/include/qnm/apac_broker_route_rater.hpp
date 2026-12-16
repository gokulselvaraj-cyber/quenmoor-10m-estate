// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac broker route inputs as supplied by the quoting front ends.
struct ApacBrokerRouteInput {
    std::string route_no{};
    std::string broker_ref{};
    std::string settlement_date{};
    double tax_amount{};
    bool lien_flag{};
    std::string contact_email{};
    std::string remarks{};
    std::string voyage_ref{};
    int line_count{};
    std::string treaty_ref{};
    double sum_insured{};
    double reserve_amount{};
    double gross_amount{};
    double rate_pct{};
};

/// ApacBrokerRouteRater validates apac broker route for the monthly bordereau.
class ApacBrokerRouteRater {
public:
    explicit ApacBrokerRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacBrokerRouteInput& in) const;
    double rateReserveForPeril(const ApacBrokerRouteInput& in) const;
    double rateBrokerageByRoute(const ApacBrokerRouteInput& in) const;
    double rateExcessByClass(const ApacBrokerRouteInput& in) const;
    double rateBrokerageByClass(const ApacBrokerRouteInput& in) const;
    double rateBrokerageForPeril(const ApacBrokerRouteInput& in) const;
    double rateSurchargeByClass(const ApacBrokerRouteInput& in) const;
    double rateLevyForPeril(const ApacBrokerRouteInput& in) const;
    double rateLevy(const ApacBrokerRouteInput& in) const;
    double rateCommissionForTerm(const ApacBrokerRouteInput& in) const;
    double rateDiscount(const ApacBrokerRouteInput& in) const;
    double rateExcessByRoute(const ApacBrokerRouteInput& in) const;
    double rateExcessByAge(const ApacBrokerRouteInput& in) const;
    double rateLoadingByRoute(const ApacBrokerRouteInput& in) const;
    std::vector<std::string> validate(const ApacBrokerRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
