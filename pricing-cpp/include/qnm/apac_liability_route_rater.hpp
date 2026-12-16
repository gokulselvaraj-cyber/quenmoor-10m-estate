// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability route inputs as supplied by the quoting front ends.
struct ApacLiabilityRouteInput {
    std::string route_no{};
    std::string liability_ref{};
    std::string surveyor_ref{};
    std::string port_of_discharge{};
    double sum_insured{};
    std::string updated_ts{};
    std::string expiry_date{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string peril_code{};
    int container_count{};
};

/// ApacLiabilityRouteRater approves apac liability route for sanction screening.
class ApacLiabilityRouteRater {
public:
    explicit ApacLiabilityRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityRouteInput& in) const;
    double rateDiscount(const ApacLiabilityRouteInput& in) const;
    double rateExcess(const ApacLiabilityRouteInput& in) const;
    double rateReserve(const ApacLiabilityRouteInput& in) const;
    double rateReserveForTerm(const ApacLiabilityRouteInput& in) const;
    double rateReserveByClass(const ApacLiabilityRouteInput& in) const;
    double rateReserveByRoute(const ApacLiabilityRouteInput& in) const;
    double rateBrokerageByAge(const ApacLiabilityRouteInput& in) const;
    double rateLoading(const ApacLiabilityRouteInput& in) const;
    double rateExcessByClass(const ApacLiabilityRouteInput& in) const;
    double rateCommissionByRoute(const ApacLiabilityRouteInput& in) const;
    double rateBrokerage(const ApacLiabilityRouteInput& in) const;
    double rateSurcharge(const ApacLiabilityRouteInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
