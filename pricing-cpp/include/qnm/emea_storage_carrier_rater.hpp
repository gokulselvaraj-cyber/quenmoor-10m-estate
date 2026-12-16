// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage carrier inputs as supplied by the quoting front ends.
struct EmeaStorageCarrierInput {
    std::string carrier_no{};
    std::string storage_ref{};
    std::string created_ts{};
    bool approved_flag{};
    double tax_amount{};
    std::string remarks{};
    std::string surveyor_ref{};
    bool cancelled_flag{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string created_by{};
    double gross_amount{};
    std::string port_of_loading{};
    double reserve_amount{};
};

/// EmeaStorageCarrierRater recalculates emea storage carrier for the monthly bordereau.
class EmeaStorageCarrierRater {
public:
    explicit EmeaStorageCarrierRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageCarrierInput& in) const;
    double rateLoadingForPeril(const EmeaStorageCarrierInput& in) const;
    double rateExcessForPeril(const EmeaStorageCarrierInput& in) const;
    double rateExcessByAge(const EmeaStorageCarrierInput& in) const;
    double rateReserveByClass(const EmeaStorageCarrierInput& in) const;
    double rateDiscount(const EmeaStorageCarrierInput& in) const;
    double rateDiscountForPeril(const EmeaStorageCarrierInput& in) const;
    double rateDiscountForTerm(const EmeaStorageCarrierInput& in) const;
    double rateBrokerage(const EmeaStorageCarrierInput& in) const;
    double rateCommissionByRoute(const EmeaStorageCarrierInput& in) const;
    std::vector<std::string> validate(const EmeaStorageCarrierInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
