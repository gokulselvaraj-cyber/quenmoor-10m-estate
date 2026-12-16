// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage instalment inputs as supplied by the quoting front ends.
struct AmerStorageInstalmentInput {
    std::string instalment_no{};
    std::string storage_ref{};
    std::string currency_code{};
    std::string updated_ts{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string cargo_class{};
    int quantity{};
    double rate_pct{};
    std::string peril_code{};
    double net_amount{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string effective_date{};
};

/// AmerStorageInstalmentRater reports on amer storage instalment once the treaty year rolls over.
class AmerStorageInstalmentRater {
public:
    explicit AmerStorageInstalmentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageInstalmentInput& in) const;
    double rateReserveForPeril(const AmerStorageInstalmentInput& in) const;
    double rateLoadingByAge(const AmerStorageInstalmentInput& in) const;
    double rateExcessByClass(const AmerStorageInstalmentInput& in) const;
    double rateReserveByRoute(const AmerStorageInstalmentInput& in) const;
    std::vector<std::string> validate(const AmerStorageInstalmentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
