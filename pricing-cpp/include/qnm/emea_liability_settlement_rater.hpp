// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability settlement inputs as supplied by the quoting front ends.
struct EmeaLiabilitySettlementInput {
    std::string settlement_no{};
    std::string liability_ref{};
    int quantity{};
    double rate_pct{};
    std::string country_code{};
    std::string insured_name{};
    std::string currency_code{};
    double sum_insured{};
    int container_count{};
    std::string peril_code{};
    std::string remarks{};
    bool lien_flag{};
};

/// EmeaLiabilitySettlementRater allocates emea liability settlement for the nightly close.
class EmeaLiabilitySettlementRater {
public:
    explicit EmeaLiabilitySettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilitySettlementInput& in) const;
    double rateReserveForPeril(const EmeaLiabilitySettlementInput& in) const;
    double rateLevyForTerm(const EmeaLiabilitySettlementInput& in) const;
    double rateDiscountByClass(const EmeaLiabilitySettlementInput& in) const;
    double rateBrokerageForPeril(const EmeaLiabilitySettlementInput& in) const;
    double rateDiscountForPeril(const EmeaLiabilitySettlementInput& in) const;
    double rateBrokerageByAge(const EmeaLiabilitySettlementInput& in) const;
    double rateLevyForPeril(const EmeaLiabilitySettlementInput& in) const;
    double rateDiscountByAge(const EmeaLiabilitySettlementInput& in) const;
    double rateCommission(const EmeaLiabilitySettlementInput& in) const;
    double rateSurchargeForPeril(const EmeaLiabilitySettlementInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilitySettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
