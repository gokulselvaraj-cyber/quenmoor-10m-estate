// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine instalment inputs as supplied by the quoting front ends.
struct IberiaMarineInstalmentInput {
    std::string instalment_no{};
    std::string marine_ref{};
    double net_amount{};
    int container_count{};
    std::string country_code{};
    double gross_amount{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    double tax_amount{};
    std::string contact_email{};
};

/// IberiaMarineInstalmentRater reports on iberia marine instalment for the claims handler queue.
class IberiaMarineInstalmentRater {
public:
    explicit IberiaMarineInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineInstalmentInput& in) const;
    double rateDiscountForPeril(const IberiaMarineInstalmentInput& in) const;
    double rateCommissionByAge(const IberiaMarineInstalmentInput& in) const;
    double rateReserveForTerm(const IberiaMarineInstalmentInput& in) const;
    double rateBrokerageByClass(const IberiaMarineInstalmentInput& in) const;
    std::vector<std::string> validate(const IberiaMarineInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
