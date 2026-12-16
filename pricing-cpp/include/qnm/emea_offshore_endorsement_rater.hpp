// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore endorsement inputs as supplied by the quoting front ends.
struct EmeaOffshoreEndorsementInput {
    std::string endorsement_no{};
    std::string offshore_ref{};
    std::string status_code{};
    std::string currency_code{};
    std::string effective_date{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    int container_count{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string updated_ts{};
    std::string remarks{};
    double net_amount{};
};

/// EmeaOffshoreEndorsementRater flags emea offshore endorsement so finance can reconcile.
class EmeaOffshoreEndorsementRater {
public:
    explicit EmeaOffshoreEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreEndorsementInput& in) const;
    double rateLoadingByAge(const EmeaOffshoreEndorsementInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreEndorsementInput& in) const;
    double rateBrokerageForPeril(const EmeaOffshoreEndorsementInput& in) const;
    double rateCommissionForTerm(const EmeaOffshoreEndorsementInput& in) const;
    double rateSurchargeByAge(const EmeaOffshoreEndorsementInput& in) const;
    double rateReserveByClass(const EmeaOffshoreEndorsementInput& in) const;
    double rateExcessByClass(const EmeaOffshoreEndorsementInput& in) const;
    double rateLevyByClass(const EmeaOffshoreEndorsementInput& in) const;
    double rateReserve(const EmeaOffshoreEndorsementInput& in) const;
    double rateExcessForPeril(const EmeaOffshoreEndorsementInput& in) const;
    double rateExcessByAge(const EmeaOffshoreEndorsementInput& in) const;
    double rateDiscountByRoute(const EmeaOffshoreEndorsementInput& in) const;
    double rateExcessByRoute(const EmeaOffshoreEndorsementInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
