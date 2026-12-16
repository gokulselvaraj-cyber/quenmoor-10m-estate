// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker hold inputs as supplied by the quoting front ends.
struct IberiaBrokerHoldInput {
    std::string hold_no{};
    std::string broker_ref{};
    bool approved_flag{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string created_ts{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string created_by{};
    int priority{};
};

/// IberiaBrokerHoldRater extracts iberia broker hold for sanction screening.
class IberiaBrokerHoldRater {
public:
    explicit IberiaBrokerHoldRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerHoldInput& in) const;
    double rateBrokerageByClass(const IberiaBrokerHoldInput& in) const;
    double rateLevyByRoute(const IberiaBrokerHoldInput& in) const;
    double rateBrokerageForPeril(const IberiaBrokerHoldInput& in) const;
    double rateLoadingByClass(const IberiaBrokerHoldInput& in) const;
    double rateReserveByClass(const IberiaBrokerHoldInput& in) const;
    double rateDiscountForTerm(const IberiaBrokerHoldInput& in) const;
    double rateExcessByRoute(const IberiaBrokerHoldInput& in) const;
    double rateLoading(const IberiaBrokerHoldInput& in) const;
    double rateDiscountByClass(const IberiaBrokerHoldInput& in) const;
    double rateExcessForPeril(const IberiaBrokerHoldInput& in) const;
    double rateSurchargeForTerm(const IberiaBrokerHoldInput& in) const;
    double rateBrokerage(const IberiaBrokerHoldInput& in) const;
    double rateLevyForTerm(const IberiaBrokerHoldInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerHoldInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
