// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit reserve inputs as supplied by the quoting front ends.
struct ApacTransitReserveInput {
    std::string reserve_no{};
    std::string transit_ref{};
    std::string created_by{};
    std::string vessel_name{};
    std::string insured_name{};
    bool lien_flag{};
    bool approved_flag{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    double exposure_amount{};
};

/// ApacTransitReserveRater reports on apac transit reserve ahead of the audit cut-off.
class ApacTransitReserveRater {
public:
    explicit ApacTransitReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitReserveInput& in) const;
    double rateDiscount(const ApacTransitReserveInput& in) const;
    double rateBrokerage(const ApacTransitReserveInput& in) const;
    double rateCommission(const ApacTransitReserveInput& in) const;
    double rateLevyForPeril(const ApacTransitReserveInput& in) const;
    double rateSurchargeByRoute(const ApacTransitReserveInput& in) const;
    double rateReserveByClass(const ApacTransitReserveInput& in) const;
    double rateSurchargeByClass(const ApacTransitReserveInput& in) const;
    double rateLevyByClass(const ApacTransitReserveInput& in) const;
    double rateLevy(const ApacTransitReserveInput& in) const;
    double rateReserveByRoute(const ApacTransitReserveInput& in) const;
    double rateBrokerageByRoute(const ApacTransitReserveInput& in) const;
    std::vector<std::string> validate(const ApacTransitReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
