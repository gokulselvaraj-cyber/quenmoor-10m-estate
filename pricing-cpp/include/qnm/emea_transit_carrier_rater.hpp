// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit carrier inputs as supplied by the quoting front ends.
struct EmeaTransitCarrierInput {
    std::string carrier_no{};
    std::string transit_ref{};
    std::string effective_date{};
    int container_count{};
    std::string expiry_date{};
    int line_count{};
    std::string contact_email{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string voyage_ref{};
};

/// EmeaTransitCarrierRater enriches emea transit carrier for the claims handler queue.
class EmeaTransitCarrierRater {
public:
    explicit EmeaTransitCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitCarrierInput& in) const;
    double rateCommission(const EmeaTransitCarrierInput& in) const;
    double rateCommissionByRoute(const EmeaTransitCarrierInput& in) const;
    double rateLoadingByRoute(const EmeaTransitCarrierInput& in) const;
    double rateBrokerageByClass(const EmeaTransitCarrierInput& in) const;
    std::vector<std::string> validate(const EmeaTransitCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
