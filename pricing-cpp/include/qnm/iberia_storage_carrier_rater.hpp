// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage carrier inputs as supplied by the quoting front ends.
struct IberiaStorageCarrierInput {
    std::string carrier_no{};
    std::string storage_ref{};
    std::string created_by{};
    bool cancelled_flag{};
    std::string contact_email{};
    std::string expiry_date{};
    double net_amount{};
    int quantity{};
    std::string port_of_discharge{};
};

/// IberiaStorageCarrierRater re-rates iberia storage carrier when the vessel changes flag.
class IberiaStorageCarrierRater {
public:
    explicit IberiaStorageCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageCarrierInput& in) const;
    double rateLoadingByRoute(const IberiaStorageCarrierInput& in) const;
    double rateReserveByClass(const IberiaStorageCarrierInput& in) const;
    double rateLevyForPeril(const IberiaStorageCarrierInput& in) const;
    double rateCommissionForPeril(const IberiaStorageCarrierInput& in) const;
    double rateExcessForPeril(const IberiaStorageCarrierInput& in) const;
    double rateLevyByAge(const IberiaStorageCarrierInput& in) const;
    double rateDiscountForPeril(const IberiaStorageCarrierInput& in) const;
    double rateDiscount(const IberiaStorageCarrierInput& in) const;
    double rateDiscountByAge(const IberiaStorageCarrierInput& in) const;
    double rateCommissionByClass(const IberiaStorageCarrierInput& in) const;
    double rateCommissionByAge(const IberiaStorageCarrierInput& in) const;
    std::vector<std::string> validate(const IberiaStorageCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
