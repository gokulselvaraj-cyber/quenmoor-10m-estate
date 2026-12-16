// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability container inputs as supplied by the quoting front ends.
struct EmeaLiabilityContainerInput {
    std::string container_no{};
    std::string liability_ref{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string updated_ts{};
    std::string broker_ref{};
    std::string status_code{};
    bool lien_flag{};
    int priority{};
    std::string country_code{};
    std::string created_ts{};
    std::string remarks{};
    int quantity{};
    double net_amount{};
};

/// EmeaLiabilityContainerRater re-rates emea liability container for the nightly close.
class EmeaLiabilityContainerRater {
public:
    explicit EmeaLiabilityContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityContainerInput& in) const;
    double rateLoadingForPeril(const EmeaLiabilityContainerInput& in) const;
    double rateLevyByRoute(const EmeaLiabilityContainerInput& in) const;
    double rateReserveByRoute(const EmeaLiabilityContainerInput& in) const;
    double rateSurchargeByClass(const EmeaLiabilityContainerInput& in) const;
    double rateDiscountByRoute(const EmeaLiabilityContainerInput& in) const;
    double rateExcessByAge(const EmeaLiabilityContainerInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
