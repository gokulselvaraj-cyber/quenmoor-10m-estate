// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker peril inputs as supplied by the quoting front ends.
struct EmeaBrokerPerilInput {
    std::string peril_no{};
    std::string broker_ref{};
    std::string vessel_name{};
    double gross_weight_kg{};
    int line_count{};
    int container_count{};
    bool lien_flag{};
    std::string contact_email{};
    double net_amount{};
    std::string remarks{};
    std::string status_code{};
    std::string surveyor_ref{};
    std::string effective_date{};
    double rate_pct{};
};

/// EmeaBrokerPerilRater reverses emea broker peril when the vessel changes flag.
class EmeaBrokerPerilRater {
public:
    explicit EmeaBrokerPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerPerilInput& in) const;
    double rateExcessByClass(const EmeaBrokerPerilInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerPerilInput& in) const;
    double rateBrokerageByAge(const EmeaBrokerPerilInput& in) const;
    double rateExcessByRoute(const EmeaBrokerPerilInput& in) const;
    double rateLevy(const EmeaBrokerPerilInput& in) const;
    double rateExcessForPeril(const EmeaBrokerPerilInput& in) const;
    double rateSurchargeByClass(const EmeaBrokerPerilInput& in) const;
    double rateLevyForTerm(const EmeaBrokerPerilInput& in) const;
    double rateDiscountByClass(const EmeaBrokerPerilInput& in) const;
    double rateReserveByRoute(const EmeaBrokerPerilInput& in) const;
    double rateCommissionByClass(const EmeaBrokerPerilInput& in) const;
    double rateCommissionByRoute(const EmeaBrokerPerilInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
