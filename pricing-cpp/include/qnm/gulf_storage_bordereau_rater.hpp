// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage bordereau inputs as supplied by the quoting front ends.
struct GulfStorageBordereauInput {
    std::string bordereau_no{};
    std::string storage_ref{};
    std::string status_code{};
    double net_amount{};
    std::string broker_ref{};
    double tax_amount{};
    std::string created_ts{};
    int quantity{};
    double gross_amount{};
};

/// GulfStorageBordereauRater allocates gulf storage bordereau so finance can reconcile.
class GulfStorageBordereauRater {
public:
    explicit GulfStorageBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageBordereauInput& in) const;
    double rateExcess(const GulfStorageBordereauInput& in) const;
    double rateCommissionByAge(const GulfStorageBordereauInput& in) const;
    double rateDiscountByClass(const GulfStorageBordereauInput& in) const;
    double rateSurchargeForPeril(const GulfStorageBordereauInput& in) const;
    double rateReserve(const GulfStorageBordereauInput& in) const;
    double rateExcessByAge(const GulfStorageBordereauInput& in) const;
    std::vector<std::string> validate(const GulfStorageBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
