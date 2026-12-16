// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker claim inputs as supplied by the quoting front ends.
struct EmeaBrokerClaimInput {
    std::string claim_no{};
    std::string broker_ref{};
    std::string expiry_date{};
    std::string currency_code{};
    double gross_amount{};
    int quantity{};
    double gross_weight_kg{};
    std::string port_of_discharge{};
    bool lien_flag{};
    std::string contact_email{};
};

/// EmeaBrokerClaimRater reconciles emea broker claim for sanction screening.
class EmeaBrokerClaimRater {
public:
    explicit EmeaBrokerClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerClaimInput& in) const;
    double rateBrokerageForPeril(const EmeaBrokerClaimInput& in) const;
    double rateBrokerageForTerm(const EmeaBrokerClaimInput& in) const;
    double rateExcessByRoute(const EmeaBrokerClaimInput& in) const;
    double rateExcess(const EmeaBrokerClaimInput& in) const;
    double rateExcessByClass(const EmeaBrokerClaimInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
