// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage coverage inputs as supplied by the quoting front ends.
struct NordicStorageCoverageInput {
    std::string coverage_no{};
    std::string storage_ref{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string remarks{};
    double sum_insured{};
    std::string contact_email{};
    double rate_pct{};
};

/// NordicStorageCoverageRater loads nordic storage coverage so finance can reconcile.
class NordicStorageCoverageRater {
public:
    explicit NordicStorageCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageCoverageInput& in) const;
    double rateExcess(const NordicStorageCoverageInput& in) const;
    double rateLevyByAge(const NordicStorageCoverageInput& in) const;
    double rateCommissionForTerm(const NordicStorageCoverageInput& in) const;
    double rateBrokerageForPeril(const NordicStorageCoverageInput& in) const;
    double rateSurchargeForTerm(const NordicStorageCoverageInput& in) const;
    double rateReserveForPeril(const NordicStorageCoverageInput& in) const;
    double rateLoadingForPeril(const NordicStorageCoverageInput& in) const;
    double rateBrokerage(const NordicStorageCoverageInput& in) const;
    double rateBrokerageByAge(const NordicStorageCoverageInput& in) const;
    std::vector<std::string> validate(const NordicStorageCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
