// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project carrier inputs as supplied by the quoting front ends.
struct NordicProjectCarrierInput {
    std::string carrier_no{};
    std::string project_ref{};
    std::string peril_code{};
    std::string voyage_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string currency_code{};
    std::string created_by{};
    double exposure_amount{};
};

/// NordicProjectCarrierRater approves nordic project carrier before it reaches the ledger.
class NordicProjectCarrierRater {
public:
    explicit NordicProjectCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectCarrierInput& in) const;
    double rateReserveByClass(const NordicProjectCarrierInput& in) const;
    double rateReserve(const NordicProjectCarrierInput& in) const;
    double rateReserveByRoute(const NordicProjectCarrierInput& in) const;
    double rateReserveForTerm(const NordicProjectCarrierInput& in) const;
    double rateLoadingForPeril(const NordicProjectCarrierInput& in) const;
    double rateDiscountByRoute(const NordicProjectCarrierInput& in) const;
    double rateCommissionByAge(const NordicProjectCarrierInput& in) const;
    double rateBrokerage(const NordicProjectCarrierInput& in) const;
    std::vector<std::string> validate(const NordicProjectCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
