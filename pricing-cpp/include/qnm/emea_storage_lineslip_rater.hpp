// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage lineslip inputs as supplied by the quoting front ends.
struct EmeaStorageLineslipInput {
    std::string lineslip_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string peril_code{};
    std::string insured_name{};
    int container_count{};
    std::string expiry_date{};
    std::string remarks{};
    int line_count{};
};

/// EmeaStorageLineslipRater loads emea storage lineslip so finance can reconcile.
class EmeaStorageLineslipRater {
public:
    explicit EmeaStorageLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageLineslipInput& in) const;
    double rateCommissionByClass(const EmeaStorageLineslipInput& in) const;
    double rateSurchargeByClass(const EmeaStorageLineslipInput& in) const;
    double rateSurchargeForPeril(const EmeaStorageLineslipInput& in) const;
    double rateExcessByAge(const EmeaStorageLineslipInput& in) const;
    double rateSurcharge(const EmeaStorageLineslipInput& in) const;
    double rateBrokerageByAge(const EmeaStorageLineslipInput& in) const;
    std::vector<std::string> validate(const EmeaStorageLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
