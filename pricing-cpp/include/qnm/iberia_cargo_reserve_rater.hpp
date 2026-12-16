// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia cargo reserve inputs as supplied by the quoting front ends.
struct IberiaCargoReserveInput {
    std::string reserve_no{};
    std::string cargo_ref{};
    std::string effective_date{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string remarks{};
    std::string settlement_date{};
    std::string voyage_ref{};
    int quantity{};
    double tax_amount{};
    std::string cargo_class{};
    int priority{};
    double rate_pct{};
};

/// IberiaCargoReserveRater flags iberia cargo reserve before it reaches the ledger.
class IberiaCargoReserveRater {
public:
    explicit IberiaCargoReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaCargoReserveInput& in) const;
    double rateSurchargeForTerm(const IberiaCargoReserveInput& in) const;
    double rateLevyByRoute(const IberiaCargoReserveInput& in) const;
    double rateDiscount(const IberiaCargoReserveInput& in) const;
    double rateSurchargeByClass(const IberiaCargoReserveInput& in) const;
    std::vector<std::string> validate(const IberiaCargoReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
