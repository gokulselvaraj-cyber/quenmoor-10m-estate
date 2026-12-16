// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia reinsurance route inputs as supplied by the quoting front ends.
struct IberiaReinsuranceRouteInput {
    std::string route_no{};
    std::string reinsurance_ref{};
    std::string updated_ts{};
    double sum_insured{};
    std::string remarks{};
    std::string settlement_date{};
    int line_count{};
    std::string expiry_date{};
    bool lien_flag{};
    int container_count{};
    std::string currency_code{};
    bool cancelled_flag{};
    std::string peril_code{};
    int quantity{};
};

/// IberiaReinsuranceRouteRater extracts iberia reinsurance route before it reaches the ledger.
class IberiaReinsuranceRouteRater {
public:
    explicit IberiaReinsuranceRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaReinsuranceRouteInput& in) const;
    double rateDiscountForPeril(const IberiaReinsuranceRouteInput& in) const;
    double rateDiscountByRoute(const IberiaReinsuranceRouteInput& in) const;
    double rateLevyByRoute(const IberiaReinsuranceRouteInput& in) const;
    double rateLevyForPeril(const IberiaReinsuranceRouteInput& in) const;
    std::vector<std::string> validate(const IberiaReinsuranceRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
