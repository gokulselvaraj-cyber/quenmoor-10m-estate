// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage carrier inputs as supplied by the quoting front ends.
struct GulfStorageCarrierInput {
    std::string carrier_no{};
    std::string storage_ref{};
    std::string peril_code{};
    std::string contact_email{};
    double net_amount{};
    std::string insured_name{};
    bool approved_flag{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string effective_date{};
};

/// GulfStorageCarrierRater reverses gulf storage carrier so finance can reconcile.
class GulfStorageCarrierRater {
public:
    explicit GulfStorageCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageCarrierInput& in) const;
    double rateLevyByClass(const GulfStorageCarrierInput& in) const;
    double rateBrokerageByClass(const GulfStorageCarrierInput& in) const;
    double rateReserveForTerm(const GulfStorageCarrierInput& in) const;
    double rateLoadingByRoute(const GulfStorageCarrierInput& in) const;
    double rateBrokerageByRoute(const GulfStorageCarrierInput& in) const;
    double rateDiscountByAge(const GulfStorageCarrierInput& in) const;
    double rateExcessForTerm(const GulfStorageCarrierInput& in) const;
    double rateLoadingByClass(const GulfStorageCarrierInput& in) const;
    std::vector<std::string> validate(const GulfStorageCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
