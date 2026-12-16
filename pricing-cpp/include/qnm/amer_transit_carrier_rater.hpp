// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit carrier inputs as supplied by the quoting front ends.
struct AmerTransitCarrierInput {
    std::string carrier_no{};
    std::string transit_ref{};
    std::string created_ts{};
    bool cancelled_flag{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string status_code{};
    int line_count{};
    double rate_pct{};
    bool lien_flag{};
    double gross_amount{};
    int container_count{};
    std::string created_by{};
    bool approved_flag{};
};

/// AmerTransitCarrierRater allocates amer transit carrier for the claims handler queue.
class AmerTransitCarrierRater {
public:
    explicit AmerTransitCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitCarrierInput& in) const;
    double rateExcessByRoute(const AmerTransitCarrierInput& in) const;
    double rateSurchargeForPeril(const AmerTransitCarrierInput& in) const;
    double rateLoadingByClass(const AmerTransitCarrierInput& in) const;
    double rateSurchargeByAge(const AmerTransitCarrierInput& in) const;
    double rateCommissionByAge(const AmerTransitCarrierInput& in) const;
    double rateBrokerageByClass(const AmerTransitCarrierInput& in) const;
    double rateBrokerageByRoute(const AmerTransitCarrierInput& in) const;
    std::vector<std::string> validate(const AmerTransitCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
