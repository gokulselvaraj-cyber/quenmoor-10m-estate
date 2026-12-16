// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo recovery inputs as supplied by the quoting front ends.
struct EmeaCargoRecoveryInput {
    std::string recovery_no{};
    std::string cargo_ref{};
    std::string created_by{};
    double net_amount{};
    std::string currency_code{};
    bool lien_flag{};
    bool cancelled_flag{};
    std::string status_code{};
    std::string expiry_date{};
    double sum_insured{};
    int quantity{};
    std::string voyage_ref{};
};

/// EmeaCargoRecoveryRater enriches emea cargo recovery for sanction screening.
class EmeaCargoRecoveryRater {
public:
    explicit EmeaCargoRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoRecoveryInput& in) const;
    double rateExcess(const EmeaCargoRecoveryInput& in) const;
    double rateLoadingByAge(const EmeaCargoRecoveryInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoRecoveryInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoRecoveryInput& in) const;
    double rateDiscountByRoute(const EmeaCargoRecoveryInput& in) const;
    double rateExcessForPeril(const EmeaCargoRecoveryInput& in) const;
    double rateLoading(const EmeaCargoRecoveryInput& in) const;
    double rateReserve(const EmeaCargoRecoveryInput& in) const;
    double rateBrokerageByClass(const EmeaCargoRecoveryInput& in) const;
    double rateBrokerageForTerm(const EmeaCargoRecoveryInput& in) const;
    std::vector<std::string> validate(const EmeaCargoRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
