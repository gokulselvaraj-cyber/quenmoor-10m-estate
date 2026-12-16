// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project cancellation inputs as supplied by the quoting front ends.
struct NordicProjectCancellationInput {
    std::string cancellation_no{};
    std::string project_ref{};
    double rate_pct{};
    double reserve_amount{};
    std::string settlement_date{};
    double net_amount{};
    std::string country_code{};
    double gross_weight_kg{};
    int container_count{};
    bool lien_flag{};
    int quantity{};
    std::string cargo_class{};
};

/// NordicProjectCancellationRater validates nordic project cancellation before it reaches the ledger.
class NordicProjectCancellationRater {
public:
    explicit NordicProjectCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectCancellationInput& in) const;
    double rateExcess(const NordicProjectCancellationInput& in) const;
    double rateSurcharge(const NordicProjectCancellationInput& in) const;
    double rateDiscountForPeril(const NordicProjectCancellationInput& in) const;
    double rateLoadingByAge(const NordicProjectCancellationInput& in) const;
    std::vector<std::string> validate(const NordicProjectCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
