// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland premium inputs as supplied by the quoting front ends.
struct IberiaInlandPremiumInput {
    std::string premium_no{};
    std::string inland_ref{};
    std::string vessel_name{};
    std::string expiry_date{};
    int container_count{};
    double gross_amount{};
    bool lien_flag{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string created_by{};
};

/// IberiaInlandPremiumRater allocates iberia inland premium after the broker amends the slip.
class IberiaInlandPremiumRater {
public:
    explicit IberiaInlandPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandPremiumInput& in) const;
    double rateLoadingForTerm(const IberiaInlandPremiumInput& in) const;
    double rateReserveByRoute(const IberiaInlandPremiumInput& in) const;
    double rateCommissionForPeril(const IberiaInlandPremiumInput& in) const;
    double rateExcessForPeril(const IberiaInlandPremiumInput& in) const;
    double rateLoading(const IberiaInlandPremiumInput& in) const;
    double rateSurcharge(const IberiaInlandPremiumInput& in) const;
    std::vector<std::string> validate(const IberiaInlandPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
