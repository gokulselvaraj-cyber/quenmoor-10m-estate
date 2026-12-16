// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo insured inputs as supplied by the quoting front ends.
struct EmeaCargoInsuredInput {
    std::string insured_no{};
    std::string cargo_ref{};
    std::string status_code{};
    bool lien_flag{};
    std::string broker_ref{};
    int quantity{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string remarks{};
};

/// EmeaCargoInsuredRater approves emea cargo insured so finance can reconcile.
class EmeaCargoInsuredRater {
public:
    explicit EmeaCargoInsuredRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoInsuredInput& in) const;
    double rateLoading(const EmeaCargoInsuredInput& in) const;
    double rateReserveByAge(const EmeaCargoInsuredInput& in) const;
    double rateLevyForPeril(const EmeaCargoInsuredInput& in) const;
    double rateExcessByAge(const EmeaCargoInsuredInput& in) const;
    double rateBrokerageByRoute(const EmeaCargoInsuredInput& in) const;
    double rateBrokerageForTerm(const EmeaCargoInsuredInput& in) const;
    std::vector<std::string> validate(const EmeaCargoInsuredInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
