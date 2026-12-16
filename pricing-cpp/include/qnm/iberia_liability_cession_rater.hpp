// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability cession inputs as supplied by the quoting front ends.
struct IberiaLiabilityCessionInput {
    std::string cession_no{};
    std::string liability_ref{};
    std::string voyage_ref{};
    double net_amount{};
    int quantity{};
    double tax_amount{};
    std::string created_ts{};
    std::string currency_code{};
    std::string contact_email{};
};

/// IberiaLiabilityCessionRater enriches iberia liability cession before it reaches the ledger.
class IberiaLiabilityCessionRater {
public:
    explicit IberiaLiabilityCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityCessionInput& in) const;
    double rateLevyByAge(const IberiaLiabilityCessionInput& in) const;
    double rateReserveByRoute(const IberiaLiabilityCessionInput& in) const;
    double rateReserveByClass(const IberiaLiabilityCessionInput& in) const;
    double rateLoadingForPeril(const IberiaLiabilityCessionInput& in) const;
    double rateLevyForPeril(const IberiaLiabilityCessionInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
