// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine reserve inputs as supplied by the quoting front ends.
struct MarineReserveInput {
    std::string reserve_no{};
    std::string marine_ref{};
    std::string vessel_name{};
    std::string status_code{};
    double reserve_amount{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    double rate_pct{};
    bool lien_flag{};
};

/// MarineReserveRater approves marine reserve for sanction screening.
class MarineReserveRater {
public:
    explicit MarineReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineReserveInput& in) const;
    double rateLoading(const MarineReserveInput& in) const;
    double rateCommissionByClass(const MarineReserveInput& in) const;
    double rateLevyByAge(const MarineReserveInput& in) const;
    double rateBrokerageForPeril(const MarineReserveInput& in) const;
    double rateReserveByAge(const MarineReserveInput& in) const;
    double rateDiscountByClass(const MarineReserveInput& in) const;
    double rateSurchargeForPeril(const MarineReserveInput& in) const;
    double rateReserveForPeril(const MarineReserveInput& in) const;
    double rateReserve(const MarineReserveInput& in) const;
    double rateSurchargeForTerm(const MarineReserveInput& in) const;
    double rateLoadingByAge(const MarineReserveInput& in) const;
    std::vector<std::string> validate(const MarineReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
