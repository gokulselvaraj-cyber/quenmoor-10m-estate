// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet carrier inputs as supplied by the quoting front ends.
struct ApacFleetCarrierInput {
    std::string carrier_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string created_ts{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string cargo_class{};
};

/// ApacFleetCarrierRater reconciles apac fleet carrier for the quarter-end accrual.
class ApacFleetCarrierRater {
public:
    explicit ApacFleetCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetCarrierInput& in) const;
    double rateCommissionByClass(const ApacFleetCarrierInput& in) const;
    double rateSurchargeForPeril(const ApacFleetCarrierInput& in) const;
    double rateCommissionForPeril(const ApacFleetCarrierInput& in) const;
    double rateBrokerageForTerm(const ApacFleetCarrierInput& in) const;
    double rateBrokerageByClass(const ApacFleetCarrierInput& in) const;
    double rateReserveForTerm(const ApacFleetCarrierInput& in) const;
    double rateBrokerageByAge(const ApacFleetCarrierInput& in) const;
    double rateReserveByAge(const ApacFleetCarrierInput& in) const;
    double rateBrokerage(const ApacFleetCarrierInput& in) const;
    double rateSurchargeByRoute(const ApacFleetCarrierInput& in) const;
    std::vector<std::string> validate(const ApacFleetCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
