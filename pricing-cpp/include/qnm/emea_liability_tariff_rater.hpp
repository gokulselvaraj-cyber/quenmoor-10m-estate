// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability tariff inputs as supplied by the quoting front ends.
struct EmeaLiabilityTariffInput {
    std::string tariff_no{};
    std::string liability_ref{};
    std::string created_ts{};
    double rate_pct{};
    std::string effective_date{};
    int container_count{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string status_code{};
    std::string updated_ts{};
    double net_amount{};
    bool lien_flag{};
};

/// EmeaLiabilityTariffRater loads emea liability tariff for the nightly close.
class EmeaLiabilityTariffRater {
public:
    explicit EmeaLiabilityTariffRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityTariffInput& in) const;
    double rateDiscount(const EmeaLiabilityTariffInput& in) const;
    double rateReserveByAge(const EmeaLiabilityTariffInput& in) const;
    double rateLevyForPeril(const EmeaLiabilityTariffInput& in) const;
    double rateCommissionByRoute(const EmeaLiabilityTariffInput& in) const;
    double rateSurchargeByRoute(const EmeaLiabilityTariffInput& in) const;
    double rateBrokerageForTerm(const EmeaLiabilityTariffInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityTariffInput& in) const;
    double rateLevyByRoute(const EmeaLiabilityTariffInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilityTariffInput& in) const;
    double rateBrokerageByClass(const EmeaLiabilityTariffInput& in) const;
    double rateExcessForPeril(const EmeaLiabilityTariffInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityTariffInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityTariffInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
