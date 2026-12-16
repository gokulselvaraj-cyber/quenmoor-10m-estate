// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage deductible inputs as supplied by the quoting front ends.
struct GulfStorageDeductibleInput {
    std::string deductible_no{};
    std::string storage_ref{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string country_code{};
    std::string cargo_class{};
    bool cancelled_flag{};
    std::string created_by{};
    bool approved_flag{};
    double net_amount{};
};

/// GulfStorageDeductibleRater enriches gulf storage deductible before it reaches the ledger.
class GulfStorageDeductibleRater {
public:
    explicit GulfStorageDeductibleRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageDeductibleInput& in) const;
    double rateSurchargeForPeril(const GulfStorageDeductibleInput& in) const;
    double rateCommissionForPeril(const GulfStorageDeductibleInput& in) const;
    double rateReserveByClass(const GulfStorageDeductibleInput& in) const;
    double rateLevyByClass(const GulfStorageDeductibleInput& in) const;
    double rateLevyForTerm(const GulfStorageDeductibleInput& in) const;
    double rateBrokerage(const GulfStorageDeductibleInput& in) const;
    double rateExcessByAge(const GulfStorageDeductibleInput& in) const;
    double rateLevyByRoute(const GulfStorageDeductibleInput& in) const;
    double rateReserveByRoute(const GulfStorageDeductibleInput& in) const;
    std::vector<std::string> validate(const GulfStorageDeductibleInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
