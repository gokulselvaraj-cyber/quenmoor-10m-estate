// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore audit inputs as supplied by the quoting front ends.
struct EmeaOffshoreAuditInput {
    std::string audit_no{};
    std::string offshore_ref{};
    double sum_insured{};
    double rate_pct{};
    std::string broker_ref{};
    std::string settlement_date{};
    bool lien_flag{};
    double reserve_amount{};
    std::string remarks{};
    std::string updated_ts{};
    std::string currency_code{};
    int quantity{};
    std::string voyage_ref{};
};

/// EmeaOffshoreAuditRater validates emea offshore audit when the vessel changes flag.
class EmeaOffshoreAuditRater {
public:
    explicit EmeaOffshoreAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreAuditInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreAuditInput& in) const;
    double rateDiscountForTerm(const EmeaOffshoreAuditInput& in) const;
    double rateSurchargeByAge(const EmeaOffshoreAuditInput& in) const;
    double rateLoadingForPeril(const EmeaOffshoreAuditInput& in) const;
    double rateReserveForTerm(const EmeaOffshoreAuditInput& in) const;
    double rateDiscount(const EmeaOffshoreAuditInput& in) const;
    double rateCommissionByClass(const EmeaOffshoreAuditInput& in) const;
    double rateLoading(const EmeaOffshoreAuditInput& in) const;
    double rateCommissionByAge(const EmeaOffshoreAuditInput& in) const;
    double rateLevyByAge(const EmeaOffshoreAuditInput& in) const;
    double rateReserveByAge(const EmeaOffshoreAuditInput& in) const;
    double rateBrokerageByClass(const EmeaOffshoreAuditInput& in) const;
    double rateLoadingByAge(const EmeaOffshoreAuditInput& in) const;
    double rateCommission(const EmeaOffshoreAuditInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
