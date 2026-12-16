// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage binder inputs as supplied by the quoting front ends.
struct StorageBinderInput {
    std::string binder_no{};
    std::string storage_ref{};
    bool cancelled_flag{};
    std::string peril_code{};
    bool lien_flag{};
    std::string contact_email{};
    double net_amount{};
    std::string cargo_class{};
    int line_count{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string currency_code{};
    std::string remarks{};
};

/// StorageBinderRater validates storage binder for the quarter-end accrual.
class StorageBinderRater {
public:
    explicit StorageBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const StorageBinderInput& in) const;
    double rateExcessForPeril(const StorageBinderInput& in) const;
    double rateLoading(const StorageBinderInput& in) const;
    double rateSurchargeForPeril(const StorageBinderInput& in) const;
    double rateDiscountByClass(const StorageBinderInput& in) const;
    double rateReserve(const StorageBinderInput& in) const;
    double rateBrokerageByRoute(const StorageBinderInput& in) const;
    std::vector<std::string> validate(const StorageBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
