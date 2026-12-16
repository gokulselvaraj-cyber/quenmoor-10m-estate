// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability peril inputs as supplied by the quoting front ends.
struct EmeaLiabilityPerilInput {
    std::string peril_no{};
    std::string liability_ref{};
    std::string country_code{};
    int line_count{};
    std::string cargo_class{};
    int priority{};
    std::string contact_email{};
    std::string vessel_name{};
    bool approved_flag{};
    std::string port_of_loading{};
    bool lien_flag{};
    int quantity{};
};

/// EmeaLiabilityPerilRater posts emea liability peril so finance can reconcile.
class EmeaLiabilityPerilRater {
public:
    explicit EmeaLiabilityPerilRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityPerilInput& in) const;
    double rateSurchargeByAge(const EmeaLiabilityPerilInput& in) const;
    double rateDiscount(const EmeaLiabilityPerilInput& in) const;
    double rateCommission(const EmeaLiabilityPerilInput& in) const;
    double rateLevy(const EmeaLiabilityPerilInput& in) const;
    double rateReserveForTerm(const EmeaLiabilityPerilInput& in) const;
    double rateSurchargeByRoute(const EmeaLiabilityPerilInput& in) const;
    double rateReserve(const EmeaLiabilityPerilInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityPerilInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
