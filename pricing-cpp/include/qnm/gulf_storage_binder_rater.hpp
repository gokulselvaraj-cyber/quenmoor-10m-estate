// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage binder inputs as supplied by the quoting front ends.
struct GulfStorageBinderInput {
    std::string binder_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    int quantity{};
    bool lien_flag{};
    std::string cargo_class{};
    double rate_pct{};
    std::string status_code{};
    bool approved_flag{};
    std::string peril_code{};
    double reserve_amount{};
    std::string country_code{};
    bool cancelled_flag{};
};

/// GulfStorageBinderRater recalculates gulf storage binder for sanction screening.
class GulfStorageBinderRater {
public:
    explicit GulfStorageBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageBinderInput& in) const;
    double rateSurchargeByAge(const GulfStorageBinderInput& in) const;
    double rateDiscountByRoute(const GulfStorageBinderInput& in) const;
    double rateLoadingByAge(const GulfStorageBinderInput& in) const;
    double rateCommissionByAge(const GulfStorageBinderInput& in) const;
    std::vector<std::string> validate(const GulfStorageBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
