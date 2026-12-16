// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea offshore container inputs as supplied by the quoting front ends.
struct EmeaOffshoreContainerInput {
    std::string container_no{};
    std::string offshore_ref{};
    bool lien_flag{};
    std::string settlement_date{};
    std::string contact_email{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string insured_name{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string updated_ts{};
    int container_count{};
    int quantity{};
    std::string broker_ref{};
};

/// EmeaOffshoreContainerRater flags emea offshore container after the broker amends the slip.
class EmeaOffshoreContainerRater {
public:
    explicit EmeaOffshoreContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaOffshoreContainerInput& in) const;
    double rateBrokerageByRoute(const EmeaOffshoreContainerInput& in) const;
    double rateLevyForTerm(const EmeaOffshoreContainerInput& in) const;
    double rateSurchargeByRoute(const EmeaOffshoreContainerInput& in) const;
    double rateDiscountForTerm(const EmeaOffshoreContainerInput& in) const;
    std::vector<std::string> validate(const EmeaOffshoreContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
