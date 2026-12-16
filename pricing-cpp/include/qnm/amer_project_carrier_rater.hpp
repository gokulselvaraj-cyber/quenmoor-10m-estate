// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project carrier inputs as supplied by the quoting front ends.
struct AmerProjectCarrierInput {
    std::string carrier_no{};
    std::string project_ref{};
    std::string status_code{};
    std::string treaty_ref{};
    double net_amount{};
    double sum_insured{};
    std::string effective_date{};
    std::string surveyor_ref{};
    std::string remarks{};
    bool approved_flag{};
    std::string country_code{};
};

/// AmerProjectCarrierRater approves amer project carrier before it reaches the ledger.
class AmerProjectCarrierRater {
public:
    explicit AmerProjectCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectCarrierInput& in) const;
    double rateLevyByAge(const AmerProjectCarrierInput& in) const;
    double rateSurcharge(const AmerProjectCarrierInput& in) const;
    double rateExcessForPeril(const AmerProjectCarrierInput& in) const;
    double rateDiscountForPeril(const AmerProjectCarrierInput& in) const;
    double rateDiscountByClass(const AmerProjectCarrierInput& in) const;
    double rateBrokerageByAge(const AmerProjectCarrierInput& in) const;
    double rateReserveByClass(const AmerProjectCarrierInput& in) const;
    double rateLoading(const AmerProjectCarrierInput& in) const;
    std::vector<std::string> validate(const AmerProjectCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
