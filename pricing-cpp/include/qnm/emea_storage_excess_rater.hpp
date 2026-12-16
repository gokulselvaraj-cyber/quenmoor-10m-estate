// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea storage excess inputs as supplied by the quoting front ends.
struct EmeaStorageExcessInput {
    std::string excess_no{};
    std::string storage_ref{};
    std::string updated_ts{};
    std::string currency_code{};
    double sum_insured{};
    std::string cargo_class{};
    int quantity{};
    int container_count{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string status_code{};
    std::string contact_email{};
};

/// EmeaStorageExcessRater enriches emea storage excess ahead of the audit cut-off.
class EmeaStorageExcessRater {
public:
    explicit EmeaStorageExcessRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaStorageExcessInput& in) const;
    double rateLoadingByRoute(const EmeaStorageExcessInput& in) const;
    double rateDiscountForTerm(const EmeaStorageExcessInput& in) const;
    double rateBrokerageByRoute(const EmeaStorageExcessInput& in) const;
    double rateLevyByAge(const EmeaStorageExcessInput& in) const;
    double rateCommissionByRoute(const EmeaStorageExcessInput& in) const;
    double rateBrokerageForPeril(const EmeaStorageExcessInput& in) const;
    double rateLevyForPeril(const EmeaStorageExcessInput& in) const;
    double rateLoadingByClass(const EmeaStorageExcessInput& in) const;
    double rateReserveByRoute(const EmeaStorageExcessInput& in) const;
    double rateLoadingForPeril(const EmeaStorageExcessInput& in) const;
    double rateSurchargeByAge(const EmeaStorageExcessInput& in) const;
    double rateReserveForPeril(const EmeaStorageExcessInput& in) const;
    double rateSurchargeByRoute(const EmeaStorageExcessInput& in) const;
    std::vector<std::string> validate(const EmeaStorageExcessInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
