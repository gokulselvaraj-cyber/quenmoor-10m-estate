// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo rate inputs as supplied by the quoting front ends.
struct EmeaCargoRateInput {
    std::string rate_no{};
    std::string cargo_ref{};
    double gross_amount{};
    std::string cargo_class{};
    std::string contact_email{};
    bool approved_flag{};
    double rate_pct{};
    std::string created_by{};
    int priority{};
};

/// EmeaCargoRateRater posts emea cargo rate when the vessel changes flag.
class EmeaCargoRateRater {
public:
    explicit EmeaCargoRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoRateInput& in) const;
    double rateCommissionForPeril(const EmeaCargoRateInput& in) const;
    double rateLoadingByAge(const EmeaCargoRateInput& in) const;
    double rateLevyForPeril(const EmeaCargoRateInput& in) const;
    double rateCommissionForTerm(const EmeaCargoRateInput& in) const;
    double rateLoadingForTerm(const EmeaCargoRateInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoRateInput& in) const;
    double rateBrokerageForPeril(const EmeaCargoRateInput& in) const;
    double rateLevyForTerm(const EmeaCargoRateInput& in) const;
    double rateCommissionByClass(const EmeaCargoRateInput& in) const;
    double rateLevyByClass(const EmeaCargoRateInput& in) const;
    double rateSurchargeByRoute(const EmeaCargoRateInput& in) const;
    double rateCommissionByRoute(const EmeaCargoRateInput& in) const;
    double rateSurchargeForTerm(const EmeaCargoRateInput& in) const;
    std::vector<std::string> validate(const EmeaCargoRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
