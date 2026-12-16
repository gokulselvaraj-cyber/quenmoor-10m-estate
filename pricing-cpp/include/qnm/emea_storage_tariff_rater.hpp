// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage tariff inputs as supplied by the quoting front ends.
struct EmeaStorageTariffInput {
    std::string tariff_no{};
    std::string storage_ref{};
    std::string voyage_ref{};
    std::string cargo_class{};
    bool approved_flag{};
    std::string peril_code{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string port_of_loading{};
};

/// EmeaStorageTariffRater re-rates emea storage tariff ahead of the audit cut-off.
class EmeaStorageTariffRater {
public:
    explicit EmeaStorageTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageTariffInput& in) const;
    double rateLoadingForPeril(const EmeaStorageTariffInput& in) const;
    double rateLevyForPeril(const EmeaStorageTariffInput& in) const;
    double rateBrokerageByClass(const EmeaStorageTariffInput& in) const;
    double rateCommissionForPeril(const EmeaStorageTariffInput& in) const;
    double rateLevyByRoute(const EmeaStorageTariffInput& in) const;
    double rateCommissionForTerm(const EmeaStorageTariffInput& in) const;
    double rateBrokerageForTerm(const EmeaStorageTariffInput& in) const;
    double rateLoadingForTerm(const EmeaStorageTariffInput& in) const;
    double rateReserveByRoute(const EmeaStorageTariffInput& in) const;
    double rateReserveByClass(const EmeaStorageTariffInput& in) const;
    std::vector<std::string> validate(const EmeaStorageTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
